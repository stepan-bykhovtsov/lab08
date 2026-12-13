static void test_boundary_sizes(void) {
    begin_test_group("Boundary sizes (1x1, 1x5, 5x1, 10x10)");

    Matrix a;
    Matrix a_before;
    Matrix b;
    MatrixStats stats;
    BorderResult res;

    begin_test_group("Minimal 1x1");
    group_next(1, "fill_columns 1x1");
    assert_equals(matrix_fill_columns(&a, 1, 1, NULL), 1);
    a_before = a;

    group_next(11, "compute_stats 1x1");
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

    group_next(5, "build_border 1x1");
    assert_equals(matrix_build_border(&a, &b, &res, NULL), 1);
    assert_true(matrices_equal_active(&a, &a_before));
    assert_equals(res.copied_count, 1);
    assert_equals(res.border_sum, 1);
    assert_equals(b.data[0][0], 1);
    end_test_group();

    begin_test_group("Single row 1x5");
    group_next(1, "fill_columns 1x5");
    assert_equals(matrix_fill_columns(&a, 1, 5, NULL), 1);
    a_before = a;

    group_next(8, "compute_stats 1x5");
    assert_equals(matrix_compute_stats(&a, &stats, NULL), 1);
    assert_equals(stats.row_sums[0], 15);
    assert_equals(stats.max_row_sum_idx, 0);
    assert_equals(stats.max_col_sum_idx, 4);
    assert_equals(stats.max_val, 5);
    assert_equals(stats.max_row, 0);
    assert_equals(stats.max_col, 4);
    assert_equals(stats.is_square, 0);

    group_next(9, "build_border 1x5");
    assert_equals(matrix_build_border(&a, &b, &res, NULL), 1);
    assert_true(matrices_equal_active(&a, &a_before));
    assert_equals(res.copied_count, 5);
    assert_equals(res.border_sum, 15);
    for (int j = 0; j < 5; j++) {
        assert_equals(b.data[0][j], j + 1);
    }
    end_test_group();

    begin_test_group("Single col 5x1");
    group_next(1, "fill_columns 5x1");
    assert_equals(matrix_fill_columns(&a, 5, 1, NULL), 1);
    a_before = a;

    group_next(8, "compute_stats 5x1");
    assert_equals(matrix_compute_stats(&a, &stats, NULL), 1);
    assert_equals(stats.col_sums[0], 15);
    assert_equals(stats.max_row_sum_idx, 4);
    assert_equals(stats.max_col_sum_idx, 0);
    assert_equals(stats.max_val, 5);
    assert_equals(stats.max_row, 4);
    assert_equals(stats.max_col, 0);
    assert_equals(stats.is_square, 0);

    group_next(9, "build_border 5x1");
    assert_equals(matrix_build_border(&a, &b, &res, NULL), 1);
    assert_true(matrices_equal_active(&a, &a_before));
    assert_equals(res.copied_count, 5);
    assert_equals(res.border_sum, 15);
    for (int i = 0; i < 5; i++) {
        assert_equals(b.data[i][0], i + 1);
    }
    end_test_group();

    begin_test_group("Max size 10x10");
    group_next(1, "fill_columns 10x10");
    assert_equals(matrix_fill_columns(&a, 10, 10, NULL), 1);
    a_before = a;

    group_next(11, "compute_stats 10x10");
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
    group_next(6, "build_border 10x10");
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

    end_test_group();
}
