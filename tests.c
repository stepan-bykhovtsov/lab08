#include "matrix.h"
#include "testing_lib/unit_tests.h"
#include <stddef.h>

static void fill_sentinel(Matrix *m, int rows, int cols, int base) {
    m->rows = rows;
    m->cols = cols;
    for (int i = 0; i < MATRIX_MAX_ROWS; i++) {
        for (int j = 0; j < MATRIX_MAX_COLS; j++) {
            m->data[i][j] = base + i * MATRIX_MAX_COLS + j;
        }
    }
}

static int matrices_equal_full(const Matrix *x, const Matrix *y) {
    if (x->rows != y->rows || x->cols != y->cols) {
        return 0;
    }
    for (int i = 0; i < MATRIX_MAX_ROWS; i++) {
        for (int j = 0; j < MATRIX_MAX_COLS; j++) {
            if (x->data[i][j] != y->data[i][j]) {
                return 0;
            }
        }
    }
    return 1;
}

static int matrices_equal_active(const Matrix *x, const Matrix *y) {
    if (x->rows != y->rows || x->cols != y->cols) {
        return 0;
    }
    for (int i = 0; i < x->rows; i++) {
        for (int j = 0; j < x->cols; j++) {
            if (x->data[i][j] != y->data[i][j]) {
                return 0;
            }
        }
    }
    return 1;
}

static int expected_border_count(int r, int c) {
    if (r == 1 && c == 1) {
        return 1;
    }
    if (r == 1) {
        return c;
    }
    if (c == 1) {
        return r;
    }
    return 2 * r + 2 * c - 4;
}

static void test_validation_and_rejection(void) {
    begin_test_group("Dimension validation and rejection");

    assert_equals(matrix_validate_dims(1, 1), 1);
    assert_equals(matrix_validate_dims(10, 10), 1);
    assert_equals(matrix_validate_dims(3, 4), 1);
    assert_equals(matrix_validate_dims(0, 5), 0);
    assert_equals(matrix_validate_dims(5, 0), 0);
    assert_equals(matrix_validate_dims(-1, 3), 0);
    assert_equals(matrix_validate_dims(3, -2), 0);
    assert_equals(matrix_validate_dims(11, 4), 0);
    assert_equals(matrix_validate_dims(4, 11), 0);

    Matrix a;
    Matrix snapshot;
    fill_sentinel(&a, 2, 3, 100);
    snapshot = a;

    assert_equals(matrix_fill_columns(NULL, 3, 3, NULL), 0);
    assert_equals(matrix_fill_columns(&a, 0, 3, NULL), 0);
    assert_true(matrices_equal_full(&a, &snapshot));
    assert_equals(matrix_fill_columns(&a, -2, 3, NULL), 0);
    assert_true(matrices_equal_full(&a, &snapshot));
    assert_equals(matrix_fill_columns(&a, 11, 3, NULL), 0);
    assert_true(matrices_equal_full(&a, &snapshot));
    assert_equals(matrix_fill_columns(&a, 3, 11, NULL), 0);
    assert_true(matrices_equal_full(&a, &snapshot));

    MatrixStats stats;
    assert_equals(matrix_compute_stats(NULL, &stats, NULL), 0);
    assert_equals(matrix_compute_stats(&a, NULL, NULL), 0);
    a.rows = 0;
    assert_equals(matrix_compute_stats(&a, &stats, NULL), 0);
    a.rows = 11;
    assert_equals(matrix_compute_stats(&a, &stats, NULL), 0);

    Matrix b;
    Matrix b_snap;
    BorderResult res;
    fill_sentinel(&b, 4, 4, -500);
    b_snap = b;

    fill_sentinel(&a, 3, 3, 1);
    assert_equals(matrix_build_border(NULL, &b, &res, NULL), 0);
    assert_equals(matrix_build_border(&a, NULL, &res, NULL), 0);
    assert_equals(matrix_build_border(&a, &b, NULL, NULL), 0);
    assert_equals(matrix_build_border(&a, &a, &res, NULL), 0);
    a.rows = 0;
    assert_equals(matrix_build_border(&a, &b, &res, NULL), 0);
    assert_true(matrices_equal_full(&b, &b_snap));
    a.rows = 3;
    a.cols = 11;
    assert_equals(matrix_build_border(&a, &b, &res, NULL), 0);
    assert_true(matrices_equal_full(&b, &b_snap));

    end_test_group();
}

static void test_rectangular_3x4(void) {
    begin_test_group("Rectangular 3x4");

    Matrix a;
    Matrix a_before;
    Matrix b;
    MatrixStats stats;
    BorderResult res;

    fill_sentinel(&a, 1, 1, -77);
    fill_sentinel(&b, 1, 1, -999);
    assert_equals(matrix_fill_columns(&a, 3, 4, NULL), 1);
    a_before = a;

    const int exp_a[3][4] = {
        {1, 4, 7, 10},
        {2, 5, 8, 11},
        {3, 6, 9, 12}
    };
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            assert_equals(a.data[i][j], exp_a[i][j]);
        }
    }

    assert_equals(matrix_compute_stats(&a, &stats, NULL), 1);
    assert_equals(stats.row_sums[0], 22);
    assert_equals(stats.row_sums[1], 26);
    assert_equals(stats.row_sums[2], 30);
    assert_equals(stats.max_row_sum_idx, 2);
    assert_equals(stats.col_sums[0], 6);
    assert_equals(stats.col_sums[1], 15);
    assert_equals(stats.col_sums[2], 24);
    assert_equals(stats.col_sums[3], 33);
    assert_equals(stats.max_col_sum_idx, 3);
    assert_equals(stats.max_val, 12);
    assert_equals(stats.max_row, 2);
    assert_equals(stats.max_col, 3);
    assert_equals(stats.is_square, 0);
    assert_equals(stats.main_diag_sum, 0);
    assert_equals(stats.sec_diag_sum, 0);

    assert_equals(matrix_build_border(&a, &b, &res, NULL), 1);
    assert_true(matrices_equal_active(&a, &a_before));
    assert_equals(b.rows, 3);
    assert_equals(b.cols, 4);
    assert_equals(res.copied_count, 10);
    assert_equals(res.border_sum, 65);

    const int exp_b[3][4] = {
        {1, 4, 7, 10},
        {2, 0, 0, 11},
        {3, 6, 9, 12}
    };
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            assert_equals(b.data[i][j], exp_b[i][j]);
        }
    }

    end_test_group();
}

static void test_square_3x3_and_4x4(void) {
    begin_test_group("Square 3x3 and 4x4");

    Matrix a;
    Matrix a_before;
    Matrix b;
    MatrixStats stats;
    BorderResult res;

    assert_equals(matrix_fill_columns(&a, 3, 3, NULL), 1);
    a_before = a;
    assert_equals(matrix_compute_stats(&a, &stats, NULL), 1);
    assert_equals(stats.row_sums[0], 12);
    assert_equals(stats.row_sums[1], 15);
    assert_equals(stats.row_sums[2], 18);
    assert_equals(stats.max_row_sum_idx, 2);
    assert_equals(stats.col_sums[0], 6);
    assert_equals(stats.col_sums[1], 15);
    assert_equals(stats.col_sums[2], 24);
    assert_equals(stats.max_col_sum_idx, 2);
    assert_equals(stats.max_val, 9);
    assert_equals(stats.max_row, 2);
    assert_equals(stats.max_col, 2);
    assert_equals(stats.is_square, 1);
    assert_equals(stats.main_diag_sum, 15);
    assert_equals(stats.sec_diag_sum, 15);

    fill_sentinel(&b, 1, 1, -999);
    assert_equals(matrix_build_border(&a, &b, &res, NULL), 1);
    assert_true(matrices_equal_active(&a, &a_before));
    assert_equals(res.copied_count, 8);
    assert_equals(res.border_sum, 40);

    const int exp_b3[3][3] = {
        {1, 4, 7},
        {2, 0, 8},
        {3, 6, 9}
    };
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            assert_equals(b.data[i][j], exp_b3[i][j]);
        }
    }

    assert_equals(matrix_fill_columns(&a, 4, 4, NULL), 1);
    a_before = a;
    assert_equals(matrix_compute_stats(&a, &stats, NULL), 1);
    assert_equals(stats.row_sums[0], 28);
    assert_equals(stats.row_sums[1], 32);
    assert_equals(stats.row_sums[2], 36);
    assert_equals(stats.row_sums[3], 40);
    assert_equals(stats.max_row_sum_idx, 3);
    assert_equals(stats.col_sums[0], 10);
    assert_equals(stats.col_sums[1], 26);
    assert_equals(stats.col_sums[2], 42);
    assert_equals(stats.col_sums[3], 58);
    assert_equals(stats.max_col_sum_idx, 3);
    assert_equals(stats.max_val, 16);
    assert_equals(stats.max_row, 3);
    assert_equals(stats.max_col, 3);
    assert_equals(stats.is_square, 1);
    assert_equals(stats.main_diag_sum, 34);
    assert_equals(stats.sec_diag_sum, 34);

    fill_sentinel(&b, 1, 1, -999);
    assert_equals(matrix_build_border(&a, &b, &res, NULL), 1);
    assert_true(matrices_equal_active(&a, &a_before));
    assert_equals(res.copied_count, 12);
    assert_equals(res.border_sum, 102);

    const int exp_b4[4][4] = {
        {1, 5, 9, 13},
        {2, 0, 0, 14},
        {3, 0, 0, 15},
        {4, 8, 12, 16}
    };
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            assert_equals(b.data[i][j], exp_b4[i][j]);
        }
    }

    end_test_group();
}

static void test_minimal_and_single_line(void) {
    begin_test_group("Minimal 1x1 and single-line 1x5, 5x1");

    Matrix a;
    Matrix a_before;
    Matrix b;
    MatrixStats stats;
    BorderResult res;

    assert_equals(matrix_fill_columns(&a, 1, 1, NULL), 1);
    a_before = a;
    assert_equals(matrix_compute_stats(&a, &stats, NULL), 1);
    assert_equals(stats.row_sums[0], 1);
    assert_equals(stats.col_sums[0], 1);
    assert_equals(stats.max_row_sum_idx, 0);
    assert_equals(stats.max_col_sum_idx, 0);
    assert_equals(stats.max_val, 1);
    assert_equals(stats.max_row, 0);
    assert_equals(stats.max_col, 0);
    assert_equals(stats.is_square, 1);
    assert_equals(stats.main_diag_sum, 1);
    assert_equals(stats.sec_diag_sum, 1);

    assert_equals(matrix_build_border(&a, &b, &res, NULL), 1);
    assert_true(matrices_equal_active(&a, &a_before));
    assert_equals(res.copied_count, 1);
    assert_equals(res.border_sum, 1);
    assert_equals(b.data[0][0], 1);

    assert_equals(matrix_fill_columns(&a, 1, 5, NULL), 1);
    a_before = a;
    assert_equals(matrix_compute_stats(&a, &stats, NULL), 1);
    assert_equals(stats.row_sums[0], 15);
    assert_equals(stats.max_row_sum_idx, 0);
    assert_equals(stats.max_col_sum_idx, 4);
    assert_equals(stats.max_val, 5);
    assert_equals(stats.max_row, 0);
    assert_equals(stats.max_col, 4);
    assert_equals(stats.is_square, 0);

    assert_equals(matrix_build_border(&a, &b, &res, NULL), 1);
    assert_true(matrices_equal_active(&a, &a_before));
    assert_equals(res.copied_count, 5);
    assert_equals(res.border_sum, 15);
    for (int j = 0; j < 5; j++) {
        assert_equals(b.data[0][j], j + 1);
    }

    assert_equals(matrix_fill_columns(&a, 5, 1, NULL), 1);
    a_before = a;
    assert_equals(matrix_compute_stats(&a, &stats, NULL), 1);
    assert_equals(stats.col_sums[0], 15);
    assert_equals(stats.max_row_sum_idx, 4);
    assert_equals(stats.max_col_sum_idx, 0);
    assert_equals(stats.max_val, 5);
    assert_equals(stats.max_row, 4);
    assert_equals(stats.max_col, 0);
    assert_equals(stats.is_square, 0);

    assert_equals(matrix_build_border(&a, &b, &res, NULL), 1);
    assert_true(matrices_equal_active(&a, &a_before));
    assert_equals(res.copied_count, 5);
    assert_equals(res.border_sum, 15);
    for (int i = 0; i < 5; i++) {
        assert_equals(b.data[i][0], i + 1);
    }

    end_test_group();
}

static void test_max_size_10x10(void) {
    begin_test_group("Boundary max size 10x10");

    Matrix a;
    Matrix a_before;
    Matrix b;
    MatrixStats stats;
    BorderResult res;

    assert_equals(matrix_fill_columns(&a, 10, 10, NULL), 1);
    a_before = a;
    assert_equals(matrix_compute_stats(&a, &stats, NULL), 1);
    assert_equals(stats.max_row_sum_idx, 9);
    assert_equals(stats.row_sums[9], 550);
    assert_equals(stats.max_col_sum_idx, 9);
    assert_equals(stats.col_sums[9], 955);
    assert_equals(stats.max_val, 100);
    assert_equals(stats.max_row, 9);
    assert_equals(stats.max_col, 9);
    assert_equals(stats.is_square, 1);
    assert_equals(stats.main_diag_sum, 505);
    assert_equals(stats.sec_diag_sum, 505);

    fill_sentinel(&b, 1, 1, -999);
    assert_equals(matrix_build_border(&a, &b, &res, NULL), 1);
    assert_true(matrices_equal_active(&a, &a_before));
    assert_equals(res.copied_count, 36);
    assert_equals(res.border_sum, 1818);

    int border_ok = 1;
    int interior_ok = 1;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            int on_border = (i == 0 || i == 9 || j == 0 || j == 9);
            if (on_border && b.data[i][j] != a.data[i][j]) {
                border_ok = 0;
            }
            if (!on_border && b.data[i][j] != 0) {
                interior_ok = 0;
            }
        }
    }
    assert_true(border_ok);
    assert_true(interior_ok);

    end_test_group();
}

static void test_tie_breaking_and_negatives(void) {
    begin_test_group("Tie-breaking and negative values");

    Matrix a;
    MatrixStats stats;

    a.rows = 3;
    a.cols = 3;
    const int custom[3][3] = {
        {1, 9, 5},
        {2, 3, 3},
        {1, 5, 9}
    };
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            a.data[i][j] = custom[i][j];
        }
    }
    assert_equals(matrix_compute_stats(&a, &stats, NULL), 1);
    assert_equals(stats.max_row_sum_idx, 0);
    assert_equals(stats.max_col_sum_idx, 1);
    assert_equals(stats.max_val, 9);
    assert_equals(stats.max_row, 0);
    assert_equals(stats.max_col, 1);

    a.rows = 2;
    a.cols = 2;
    a.data[0][0] = -8;
    a.data[0][1] = -3;
    a.data[1][0] = -5;
    a.data[1][1] = -3;
    assert_equals(matrix_compute_stats(&a, &stats, NULL), 1);
    assert_equals(stats.max_val, -3);
    assert_equals(stats.max_row, 0);
    assert_equals(stats.max_col, 1);
    assert_equals(stats.max_row_sum_idx, 1);
    assert_equals(stats.max_col_sum_idx, 1);

    end_test_group();
}

static void test_all_sizes_properties(void) {
    begin_test_group("Properties across all 100 valid sizes (1..10 x 1..10)");

    int count_formula_ok = 1;
    int sum_formula_ok = 1;
    int border_copy_ok = 1;
    int interior_zero_ok = 1;
    int border_sum_ok = 1;
    int preservation_ok = 1;

    for (int r = 1; r <= MATRIX_MAX_ROWS; r++) {
        for (int c = 1; c <= MATRIX_MAX_COLS; c++) {
            Matrix a;
            Matrix a_before;
            Matrix b;
            MatrixStats stats;
            BorderResult res;

            if (!matrix_fill_columns(&a, r, c, NULL)) {
                count_formula_ok = 0;
                continue;
            }
            a_before = a;

            if (!matrix_compute_stats(&a, &stats, NULL)) {
                sum_formula_ok = 0;
                continue;
            }

            int n = r * c;
            int expected_total = n * (n + 1) / 2;
            int row_total = 0;
            for (int i = 0; i < r; i++) {
                row_total += stats.row_sums[i];
            }
            int col_total = 0;
            for (int j = 0; j < c; j++) {
                col_total += stats.col_sums[j];
            }
            if (row_total != expected_total || col_total != expected_total) {
                sum_formula_ok = 0;
            }

            fill_sentinel(&b, 1, 1, -123);
            if (!matrix_build_border(&a, &b, &res, NULL)) {
                border_copy_ok = 0;
                continue;
            }

            if (!matrices_equal_active(&a, &a_before)) {
                preservation_ok = 0;
            }

            if (res.copied_count != expected_border_count(r, c)) {
                count_formula_ok = 0;
            }

            int b_total = 0;
            for (int i = 0; i < r; i++) {
                for (int j = 0; j < c; j++) {
                    int on_border = (i == 0 || i == r - 1 || j == 0 || j == c - 1);
                    if (on_border) {
                        if (b.data[i][j] != a.data[i][j]) {
                            border_copy_ok = 0;
                        }
                    } else {
                        if (b.data[i][j] != 0) {
                            interior_zero_ok = 0;
                        }
                    }
                    b_total += b.data[i][j];
                }
            }
            if (b_total != res.border_sum) {
                border_sum_ok = 0;
            }
        }
    }

    assert_true(count_formula_ok);
    assert_true(sum_formula_ok);
    assert_true(border_copy_ok);
    assert_true(interior_zero_ok);
    assert_true(border_sum_ok);
    assert_true(preservation_ok);

    end_test_group();
}

static void test_ops_and_stats_bounds(void) {
    begin_test_group("Operation counters and stats bounds");

    Matrix a;
    Matrix b;
    MatrixStats stats;
    BorderResult res;
    MatrixOps ops;

    ops.reads = 77;
    ops.writes = 88;
    ops.comparisons = 99;
    ops.additions = 111;
    matrix_ops_reset(NULL);
    matrix_ops_reset(&ops);
    assert_equals(ops.reads, 0);
    assert_equals(ops.writes, 0);
    assert_equals(ops.comparisons, 0);
    assert_equals(ops.additions, 0);

    assert_equals(matrix_fill_columns(&a, 3, 3, &ops), 1);
    assert_equals(ops.reads, 0);
    assert_equals(ops.writes, 9);
    assert_equals(ops.comparisons, 0);
    assert_equals(ops.additions, 0);

    for (int i = 0; i < MATRIX_MAX_ROWS; i++) {
        stats.row_sums[i] = -999;
    }
    for (int j = 0; j < MATRIX_MAX_COLS; j++) {
        stats.col_sums[j] = -999;
    }

    matrix_ops_reset(&ops);
    assert_equals(matrix_compute_stats(&a, &stats, &ops), 1);
    assert_equals(ops.reads, 15);
    assert_equals(ops.writes, 0);
    assert_equals(ops.comparisons, 12);
    assert_equals(ops.additions, 24);
    assert_equals(stats.row_sums[3], -999);
    assert_equals(stats.row_sums[9], -999);
    assert_equals(stats.col_sums[3], -999);
    assert_equals(stats.col_sums[9], -999);

    matrix_ops_reset(&ops);
    assert_equals(matrix_build_border(&a, &b, &res, &ops), 1);
    assert_equals(ops.reads, 8);
    assert_equals(ops.writes, 9);
    assert_equals(ops.comparisons, 9);
    assert_equals(ops.additions, 16);

    end_test_group();
}

int main(void) {
    begin_testing();
    test_validation_and_rejection();
    test_rectangular_3x4();
    test_square_3x3_and_4x4();
    test_minimal_and_single_line();
    test_max_size_10x10();
    test_tie_breaking_and_negatives();
    test_all_sizes_properties();
    test_ops_and_stats_bounds();
    return end_testing();
}
