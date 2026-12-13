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

    group_next(6, "Multi-size invariants");
    assert_true(count_formula_ok);
    assert_true(sum_formula_ok);
    assert_true(border_copy_ok);
    assert_true(interior_zero_ok);
    assert_true(border_sum_ok);
    assert_true(preservation_ok);

    end_test_group();
}
