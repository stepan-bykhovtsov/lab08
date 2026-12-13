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

    group_next(4, "matrix_ops_reset");
    assert_equals(ops.reads, 0);
    assert_equals(ops.writes, 0);
    assert_equals(ops.comparisons, 0);
    assert_equals(ops.additions, 0);

    group_next(5, "fill_columns ops");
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
    group_next(9, "compute_stats ops and sentinel bounds");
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
    group_next(5, "build_border ops");
    assert_equals(matrix_build_border(&a, &b, &res, &ops), 1);
    assert_equals(ops.reads, 8);
    assert_equals(ops.writes, 9);
    assert_equals(ops.comparisons, 9);
    assert_equals(ops.additions, 16);

    end_test_group();
}
