#include "unit_tests.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define LOGGED_FAILED_TESTS_COUNT 16
#define MAX_TEST_GROUP_NAMES 128

double test_epsilon = 1e-8;

struct test_group {
    struct test_group* parent;
    const char* name;
    int index;
    struct test_list* tests;
    struct test_group_list* subgroups;
    int passed_tests;
    int failed_tests;
} root_test_group;

struct test_group_list {
    struct test_group this;
    struct test_group_list* next;
};

struct test {
    int index;
    int succeed;
};

struct test_list {
    struct test this;
    struct test_list* next;
};

struct test_group *cur_test_group;
int test_level = 0;

void print_prefix_int(int c) {
    for (int i = 0; i < c; i++) {
        printf("│ ");
    }

}

void print_prefix() {
    print_prefix_int(test_level);
}

void begin_test_group(const char* name) {
    print_prefix_int(test_level - 1);
    printf("├─%s\n", name);
    test_level++;

    struct test_group_list *a = malloc(sizeof(struct test_group_list));
    if (a == NULL) {
        return;
    }

    a->next = cur_test_group->subgroups;
    cur_test_group->subgroups = a;
    a->this.name = name;
    a->this.tests = 0;
    a->this.failed_tests = 0;
    a->this.passed_tests = 0;
    a->this.subgroups = 0;
    a->this.index = a->next == 0 ? 0 : a->next->this.index + 1;
    a->this.parent = cur_test_group;

    cur_test_group = &a->this;
}

void end_test_group() {
    print_prefix_int(test_level - 1);
    printf("└─ %d PASSED %d FAILED\n", cur_test_group->passed_tests, cur_test_group->failed_tests);
    if (cur_test_group == &root_test_group || cur_test_group->parent == NULL) {
        return;
    }
    cur_test_group->parent->passed_tests += cur_test_group->passed_tests;
    cur_test_group->parent->failed_tests += cur_test_group->failed_tests;
    cur_test_group = cur_test_group->parent;
    test_level--;
}

int assert_all_cnt = 0;
void group_next(int cnt, const char* name) {
    assert_all_cnt = cnt;
    begin_test_group(name);
}


void begin_testing(void) {
#ifdef _WIN32
    // Включаем UTF-8 для вывода в консоль Windows
    SetConsoleOutputCP(CP_UTF8);
    // (Опционально) включаем UTF-8 для ввода
    SetConsoleCP(CP_UTF8);

    // Включаем поддержку ANSI-цветов в старых консолях Windows 10
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleMode(hOut, &dwMode)) {
        SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif


    printf("Testing...\nAll tests\n");
    root_test_group.parent = 0;
    root_test_group.index = 0;
    root_test_group.name = "All tests";
    root_test_group.subgroups = 0;
    root_test_group.tests = 0;
    root_test_group.failed_tests = 0;
    root_test_group.passed_tests = 0;
    test_level = 1;

    cur_test_group = &root_test_group;
}

void print_tests(const struct test_list* cur, int level) {
    if (cur == 0) return;
    print_tests(cur->next, level);
    if (cur->this.succeed == 0) {
        print_prefix_int(level-1);
        printf("├─Test %d: FAIL\n", cur->this.index + 1);
    }
}

void print_group(const struct test_group* cur, int level);

void print_subgroups(const struct test_group_list* cur, int level) {
    if (cur == 0) return;
    print_subgroups(cur->next, level);
    print_group(&cur->this, level);
}

void print_group(const struct test_group* cur, int level) {
    if (cur == 0) return;
    print_prefix_int(level - 1);
    if (level > 0) {
        printf("├─");
    }
    printf("%s PASSED: %d, FAILED: %d\n", cur->name, cur->passed_tests, cur->failed_tests);
    level++;
    if (cur->failed_tests) {
        print_tests(cur->tests, level);
        print_subgroups(cur->subgroups, level);
    }
    else {
    }
}

void free_tests(struct test_list* cur) {
    if (cur == NULL) return;
    free_tests(cur->next);
    free(cur);
}

void free_group(struct test_group* cur);

void free_subgroups(struct test_group_list* cur) {
    if (cur == NULL) return;
    free_subgroups(cur->next);
    free_group(&cur->this);
    free(cur);
}

void free_group(struct test_group* cur) {
    if (cur == NULL) return;
    free_tests(cur->tests);
    cur->tests = NULL;
    free_subgroups(cur->subgroups);
    cur->subgroups = NULL;
}

int end_testing(void) {
    while (cur_test_group != &root_test_group) {
        end_test_group();
    }

    printf("Testing finished!\n");

    print_group(&root_test_group, 0);

    printf("\n%d passed, %d failed\n", root_test_group.passed_tests, root_test_group.failed_tests);

    free_group(&root_test_group);
    cur_test_group = &root_test_group;
    test_level = 0;

    return root_test_group.failed_tests > 255 ? 255 : root_test_group.failed_tests;
}

void assert_base_postfix(int okay) {
    if (assert_all_cnt > 0) {
        assert_all_cnt--;
        if (assert_all_cnt == 0) {
            end_test_group();
        }
    }
}
void assert_base(int okay) {
    struct test_list* a = malloc(sizeof(struct test_list));
    if (a == NULL) {
        return;
    }
    a->this.index = cur_test_group->tests == 0 ? 0 : cur_test_group->tests->this.index + 1;

    if (okay) {
        cur_test_group->passed_tests++;
        a->this.succeed = 1;
    }
    else {
        cur_test_group->failed_tests++;
        a->this.succeed = 0;
    }

    a->next = cur_test_group->tests;
    cur_test_group->tests = a;

    print_prefix_int(test_level - 1);
    printf("├─Test %d: %s", a->this.index + 1, okay ? "PASS" : "FAIL");
}

void assert_true(int okay) {
    assert_base(okay);
    printf("\n");
    assert_base_postfix(okay);
}

int str_equals(const char* a, const char* b) {
    int i = 0;
    while (a[i] != 0 || b[i] != 0) {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return 1;
}

void assert_string_equals(const char* actual, const char* expected) {
    int equals = str_equals(expected, actual);
    assert_base(equals);
    printf("\t (expected '%s'\t got '%s')\n", expected, actual);
    assert_base_postfix(equals);
}

void assert_equals(double actual, double expected) {
    int okay = fabs(expected - actual) < test_epsilon;
    assert_base(okay);
    printf("\t (expected %lf\t got %lf\t delta = %lf)\n", expected, actual, fabs(expected-actual));
    assert_base_postfix(okay);
}

void set_double_testing_epsilon(double epsilon) {
    test_epsilon = epsilon;
}
