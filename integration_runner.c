#include "testing_lib/integration_tests.h"

int main(int argc, char **argv) {
#ifdef _WIN32
    const char *default_exe = "lab08.exe";
#else
    const char *default_exe = "./lab08";
#endif
    const char *executable = (argc > 1) ? argv[1] : default_exe;
    const char *tests_folder = (argc > 2) ? argv[2] : "../integration_cases";
    return run_integration_tests(executable, tests_folder);
}
