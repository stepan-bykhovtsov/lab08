#ifdef _WIN32
  #define _CRT_SECURE_NO_WARNINGS
  #include <fcntl.h>
  #include <io.h>
  #include <windows.h>
#else
  #include <fcntl.h>
  #include <glob.h>
  #include <sys/wait.h>
  #include <unistd.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "integration_tests.h"

typedef void (*test_cb)(const char *in_path, void *ctx);

/* ============== Платформенный слой ============== */
#ifdef _WIN32

static int os_run_process(const char *bin, const char *in_path,
                          FILE **out_file, int *exit_code) {
    SECURITY_ATTRIBUTES sa = { sizeof(sa), NULL, TRUE };

    HANDLE h_in = CreateFileA(in_path, GENERIC_READ, FILE_SHARE_READ, &sa,
                              OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h_in == INVALID_HANDLE_VALUE) return 0;

    char tmp_dir[MAX_PATH], tmp_path[MAX_PATH];
    GetTempPathA(sizeof(tmp_dir), tmp_dir);
    GetTempFileNameA(tmp_dir, "tst", 0, tmp_path);

    HANDLE h_out = CreateFileA(
        tmp_path, GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, CREATE_ALWAYS,
        FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, NULL);
    if (h_out == INVALID_HANDLE_VALUE) {
        CloseHandle(h_in);
        return 0;
    }

    STARTUPINFOA si = {0};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput = h_in;
    si.hStdOutput = h_out;
    si.hStdError = GetStdHandle(STD_ERROR_HANDLE);

    char cmd[1024];
    snprintf(cmd, sizeof(cmd), "\"%s\"", bin);

    PROCESS_INFORMATION pi = {0};
    BOOL ok = CreateProcessA(NULL, cmd, NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi);
    CloseHandle(h_in);

    if (!ok) {
        CloseHandle(h_out);
        return 0;
    }

    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 0;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    SetFilePointer(h_out, 0, NULL, FILE_BEGIN);
    int fd = _open_osfhandle((intptr_t)h_out, _O_RDONLY | _O_BINARY);
    if (fd == -1) {
        CloseHandle(h_out);
        return 0;
    }

    *out_file = _fdopen(fd, "rb");
    if (!*out_file) {
        _close(fd);
        return 0;
    }

    *exit_code = (int)code;
    return 1;
}

static int os_for_each_stdin(const char *dir, test_cb cb, void *ctx) {
    char pattern[MAX_PATH];
    snprintf(pattern, sizeof(pattern), "%s/*.stdin", dir);

    WIN32_FIND_DATAA ffd;
    HANDLE h = FindFirstFileA(pattern, &ffd);
    if (h == INVALID_HANDLE_VALUE) return 0;

    int count = 0;
    do {
        if (!(ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            char path[MAX_PATH];
            snprintf(path, sizeof(path), "%s/%s", dir, ffd.cFileName);
            cb(path, ctx);
            count++;
        }
    } while (FindNextFileA(h, &ffd));

    FindClose(h);
    return count;
}

#else /* POSIX (Linux / macOS) */

static int os_run_process(const char *bin, const char *in_path,
                          FILE **out_file, int *exit_code) {
    FILE *actual = tmpfile();
    if (!actual) return 0;
    fflush(stdout);

    pid_t pid = fork();
    if (pid < 0) {
        fclose(actual);
        return 0;
    }
    if (pid == 0) {
        int in_fd = open(in_path, O_RDONLY);
        if (in_fd < 0) _exit(127);

        dup2(in_fd, STDIN_FILENO);
        dup2(fileno(actual), STDOUT_FILENO);
        close(in_fd);

        char *argv[] = {(char *)bin, NULL};
        execv(bin, argv);
        _exit(127);
    }

    int status = 0;
    waitpid(pid, &status, 0);
    rewind(actual);

    *out_file = actual;
    *exit_code = WIFEXITED(status) ? WEXITSTATUS(status) : -1;
    return 1;
}

static int os_for_each_stdin(const char *dir, test_cb cb, void *ctx) {
    char pattern[512];
    snprintf(pattern, sizeof(pattern), "%s/*.stdin", dir);

    glob_t g = {0};
    if (glob(pattern, 0, NULL, &g) != 0) return 0;

    for (size_t i = 0; i < g.gl_pathc; i++) {
        cb(g.gl_pathv[i], ctx);
    }

    int count = (int)g.gl_pathc;
    globfree(&g);
    return count;
}

#endif

/* ============== Общая логика ============== */
static int read_norm(FILE *f) {
    int c;
    do { c = fgetc(f); } while (c == '\r'); // Нормализуем CRLF -> LF
    return c;
}

static int compare_files(FILE *exp, FILE *act, size_t *diff_line) {
    int c1, c2;
    size_t line = 1;
    do {
        c1 = read_norm(exp);
        c2 = read_norm(act);
        if (c1 != c2) {
            *diff_line = line;
            printf("%c (%d) (exp) vs %c (%d) (act)", c1, c1, c2, c2);
            return 0;
        }
        if (c1 == '\n') line++;
    } while (c1 != EOF);
    return 1;
}

typedef struct {
    const char *bin;
    int failed;
} run_ctx;

static void run_test(const char *in_path, void *raw_ctx) {
    run_ctx *ctx = (run_ctx *)raw_ctx;
    size_t stem_len = strlen(in_path) - strlen(".stdin");

    char out_path[512];
    snprintf(out_path, sizeof(out_path), "%.*s.stdout", (int)stem_len, in_path);

    FILE *expected = fopen(out_path, "rb");
    if (!expected) {
        fprintf(stderr, "[SKIP] %.*s (no file .stdout)\n", (int)stem_len, in_path);
        return;
    }

    FILE *actual = NULL;
    int exit_code = -1;
    if (!os_run_process(ctx->bin, in_path, &actual, &exit_code)) {
        printf("[FAIL] %.*s (could run process)\n", (int)stem_len, in_path);
        fclose(expected);
        ctx->failed++;
        return;
    }

    size_t diff_line = 0;
    if (exit_code != 0) {
        printf("[FAIL] %.*s (exit code: %d)\n", (int)stem_len, in_path, exit_code);
        ctx->failed++;
    } else if (!compare_files(expected, actual, &diff_line)) {
        printf("[FAIL] %.*s (stdin delta %zu)\n", (int)stem_len, in_path, diff_line);
        ctx->failed++;
    } else {
        printf("[PASS] %.*s\n", (int)stem_len, in_path);
    }

    fclose(expected);
    fclose(actual);
}

int run_integration_tests(const char* executable, const char* tests_folder) {
    run_ctx ctx = { executable, 0 };
    int total = os_for_each_stdin(tests_folder, run_test, &ctx);

    if (total == 0) {
        fprintf(stderr, "Tests *.stdin not found in: %s\n", tests_folder);
        return 1;
    }

    printf("\nTotal: %d, failed: %d\n", total, ctx.failed);
    return ctx.failed > 0 ? 1 : 0;
}