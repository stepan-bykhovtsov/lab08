static void test_square_3x3_and_4x4(void) {
    begin_test_group("Square 3x3 and 4x4");

    Matrix a;
    Matrix a_before;
    Matrix b;
    MatrixStats stats;
    BorderResult res;

    begin_test_group("Square 3x3");
    group_next(1, "fill_columns 3x3");
    assert_equals(matrix_fill_columns(&a, 3, 3, NULL), 1);
    a_before = a;

    group_next(15, "compute_stats 3x3");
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
    group_next(13, "build_border 3x3");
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
    end_test_group();

    begin_test_group("Square 4x4");
    group_next(1, "fill_columns 4x4");
    assert_equals(matrix_fill_columns(&a, 4, 4, NULL), 1);
    a_before = a;

    group_next(17, "compute_stats 4x4");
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
    group_next(20, "build_border 4x4");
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

    end_test_group();
}
