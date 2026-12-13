static void test_validation_and_rejection(void) {
    begin_test_group("Dimension validation and rejection");

    group_next(9, "matrix_validate_dims");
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

    group_next(9, "matrix_fill_columns invalid args");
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
    group_next(4, "matrix_compute_stats invalid args");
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
    group_next(8, "matrix_build_border invalid args");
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
