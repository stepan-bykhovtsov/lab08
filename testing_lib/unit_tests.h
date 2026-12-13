#ifndef LAB05_TESTS_H
#define LAB05_TESTS_H

void begin_test_group(const char* name);
void end_test_group();
void begin_testing(void);
int end_testing(void);
void assert_true(int okay);
void assert_equals(double actual, double expected);
void assert_string_equals(const char* actual, const char* expected);
void set_double_testing_epsilon(double epsilon);
void group_next(int cnt, const char* name);

#endif //LAB05_TESTS_H
