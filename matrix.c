#include "matrix.h"
#include <stddef.h>

static void inc_read(MatrixOps *ops) {
    if (ops != NULL) {
        ops->reads++;
    }
}

static void inc_write(MatrixOps *ops) {
    if (ops != NULL) {
        ops->writes++;
    }
}

static void inc_cmp(MatrixOps *ops) {
    if (ops != NULL) {
        ops->comparisons++;
    }
}

static void inc_add(MatrixOps *ops) {
    if (ops != NULL) {
        ops->additions++;
    }
}

int matrix_validate_dims(int rows, int cols) {
    return rows >= 1 && rows <= MATRIX_MAX_ROWS &&
           cols >= 1 && cols <= MATRIX_MAX_COLS;
}

void matrix_ops_reset(MatrixOps *ops) {
    if (ops != NULL) {
        ops->reads = 0;
        ops->writes = 0;
        ops->comparisons = 0;
        ops->additions = 0;
    }
}

int matrix_fill_columns(Matrix *a, int rows, int cols, MatrixOps *ops) {
    if (a == NULL || !matrix_validate_dims(rows, cols)) {
        return 0;
    }

    a->rows = rows;
    a->cols = cols;

    int value = 1;
    for (int j = 0; j < cols; j++) {
        for (int i = 0; i < rows; i++) {
            a->data[i][j] = value;
            value++;
            inc_write(ops);
        }
    }

    return 1;
}

int matrix_compute_stats(const Matrix *a, MatrixStats *stats, MatrixOps *ops) {
    if (a == NULL || stats == NULL || !matrix_validate_dims(a->rows, a->cols)) {
        return 0;
    }

    int rows = a->rows;
    int cols = a->cols;

    for (int i = 0; i < rows; i++) {
        stats->row_sums[i] = 0;
    }
    for (int j = 0; j < cols; j++) {
        stats->col_sums[j] = 0;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int val = a->data[i][j];
            inc_read(ops);

            stats->row_sums[i] += val;
            stats->col_sums[j] += val;
            inc_add(ops);
            inc_add(ops);

            if (i == 0 && j == 0) {
                stats->max_val = val;
                stats->max_row = 0;
                stats->max_col = 0;
            } else {
                inc_cmp(ops);
                if (val > stats->max_val) {
                    stats->max_val = val;
                    stats->max_row = i;
                    stats->max_col = j;
                }
            }
        }
    }

    stats->max_row_sum_idx = 0;
    for (int i = 1; i < rows; i++) {
        inc_cmp(ops);
        if (stats->row_sums[i] > stats->row_sums[stats->max_row_sum_idx]) {
            stats->max_row_sum_idx = i;
        }
    }

    stats->max_col_sum_idx = 0;
    for (int j = 1; j < cols; j++) {
        inc_cmp(ops);
        if (stats->col_sums[j] > stats->col_sums[stats->max_col_sum_idx]) {
            stats->max_col_sum_idx = j;
        }
    }

    if (rows == cols) {
        stats->is_square = 1;
        stats->main_diag_sum = 0;
        stats->sec_diag_sum = 0;
        for (int i = 0; i < rows; i++) {
            stats->main_diag_sum += a->data[i][i];
            stats->sec_diag_sum += a->data[i][rows - 1 - i];
            inc_read(ops);
            inc_read(ops);
            inc_add(ops);
            inc_add(ops);
        }
    } else {
        stats->is_square = 0;
        stats->main_diag_sum = 0;
        stats->sec_diag_sum = 0;
    }

    return 1;
}

int matrix_build_border(const Matrix *a, Matrix *b, BorderResult *res, MatrixOps *ops) {
    if (a == NULL || b == NULL || res == NULL || a == b) {
        return 0;
    }

    int target_rows = a->rows;
    int target_cols = a->rows;
    if (!matrix_validate_dims(target_rows, target_cols)) {
        return 0;
    }

    b->rows = target_rows;
    b->cols = target_cols;
    res->copied_count = 0;
    res->border_sum = 0;

    for (int i = 0; i < target_rows; i++) {
        for (int j = 0; j < target_cols; j++) {
            inc_cmp(ops);
            if (i == 0 || i == target_rows - 1 || j == 0 || j == target_cols - 1) {
                int val = a->data[i][j];
                inc_read(ops);
                b->data[i][j] = val;
                inc_write(ops);
                res->copied_count++;
                res->border_sum += val;
                inc_add(ops);
                inc_add(ops);
            } else {
                b->data[i][j] = 0;
                inc_write(ops);
            }
        }
    }

    return 1;
}
