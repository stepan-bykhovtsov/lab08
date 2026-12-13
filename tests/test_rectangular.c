static void test_rectangular_3x4(void) {
    begin_test_group("Rectangular 3x4");

    Matrix a;
    Matrix a_before;
    Matrix b;
    MatrixStats stats;
    BorderResult res;

    fill_sentinel(&a, 1, 1, -77);
    fill_sentinel(&b, 1, 1, -999);

    group_next(13, "fill_columns 3x4");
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

    group_next(16, "compute_stats 3x4");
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

    group_next(18, "build_border 3x4");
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
