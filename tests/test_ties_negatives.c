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

    group_next(6, "Tie-breaking 3x3");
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

    group_next(6, "Negative values 2x2");
    assert_equals(matrix_compute_stats(&a, &stats, NULL), 1);
    assert_equals(stats.max_val, -3);
    assert_equals(stats.max_row, 0);
    assert_equals(stats.max_col, 1);
    assert_equals(stats.max_row_sum_idx, 1);
    assert_equals(stats.max_col_sum_idx, 1);

    end_test_group();
}
