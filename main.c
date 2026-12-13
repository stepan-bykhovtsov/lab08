#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "matrix.h"

static const char *skip_ws(const char *s) {
    while (*s != '\0' && isspace((unsigned char)*s)) {
        s++;
    }
    return s;
}

static int parse_int_token(const char **cursor, int *out) {
    const char *start = skip_ws(*cursor);
    if (*start == '\0') {
        return 0;
    }

    errno = 0;
    char *end = NULL;
    long val = strtol(start, &end, 10);
    if (end == start || errno == ERANGE || val < INT_MIN || val > INT_MAX) {
        return 0;
    }
    if (*end != '\0' && !isspace((unsigned char)*end)) {
        return 0;
    }

    *out = (int)val;
    *cursor = end;
    return 1;
}

static int parse_line_tokens(int vals[2], int *count) {
    char buf[256];
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 0;
    }

    size_t len = strlen(buf);
    if (len == sizeof(buf) - 1 && buf[len - 1] != '\n' && !feof(stdin)) {
        return 0;
    }

    const char *cursor = skip_ws(buf);
    while (*cursor != '\0') {
        if (*count >= 2) {
            return 0;
        }
        int v = 0;
        if (!parse_int_token(&cursor, &v)) {
            return 0;
        }
        vals[*count] = v;
        (*count)++;
        cursor = skip_ws(cursor);
    }

    return 1;
}

static int read_dimensions(int *rows, int *cols) {
    int vals[2] = {0, 0};
    int count = 0;

    if (!parse_line_tokens(vals, &count) || count == 0) {
        return 0;
    }
    if (count == 1) {
        if (!parse_line_tokens(vals, &count) || count != 2) {
            return 0;
        }
    }

    *rows = vals[0];
    *cols = vals[1];
    return 1;
}

static void print_matrix(const char *label, const Matrix *m) {
    printf("%s (%dx%d):\n", label, m->rows, m->cols);
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            printf("%s%3d", j > 0 ? " " : "", m->data[i][j]);
        }
        printf("\n");
    }
}

static void print_int_array(const char *label, const int *arr, int len) {
    printf("%s:", label);
    for (int i = 0; i < len; i++) {
        printf(" %d", arr[i]);
    }
    printf("\n");
}

int main(void) {
    printf("Enter rows (1..%d) and cols (1..%d):\n", MATRIX_MAX_ROWS, MATRIX_MAX_COLS);

    int rows = 0;
    int cols = 0;
    if (!read_dimensions(&rows, &cols)) {
        printf("Error: invalid input. Expected two integers r and c.\n");
        return 0;
    }

    if (!matrix_validate_dims(rows, cols)) {
        printf("Error: dimensions out of range (1 <= r <= %d, 1 <= c <= %d).\n",
               MATRIX_MAX_ROWS, MATRIX_MAX_COLS);
        return 0;
    }

    Matrix a;
    if (!matrix_fill_columns(&a, rows, cols, NULL)) {
        printf("Error: failed to initialize matrix A.\n");
        return 0;
    }

    MatrixStats stats;
    if (!matrix_compute_stats(&a, &stats, NULL)) {
        printf("Error: failed to compute matrix A statistics.\n");
        return 0;
    }

    Matrix b;
    BorderResult border;
    if (!matrix_build_border(&a, &b, &border, NULL)) {
        printf("Error: failed to build border matrix B.\n");
        return 0;
    }

    print_matrix("Matrix A", &a);
    print_int_array("Row sums", stats.row_sums, a.rows);
    printf("Max row sum index: %d (sum = %d)\n",
           stats.max_row_sum_idx, stats.row_sums[stats.max_row_sum_idx]);
    print_int_array("Col sums", stats.col_sums, a.cols);
    printf("Max col sum index: %d (sum = %d)\n",
           stats.max_col_sum_idx, stats.col_sums[stats.max_col_sum_idx]);
    printf("Max element: %d at (%d, %d)\n",
           stats.max_val, stats.max_row, stats.max_col);

    if (stats.is_square) {
        printf("Main diagonal sum: %d\n", stats.main_diag_sum);
        printf("Secondary diagonal sum: %d\n", stats.sec_diag_sum);
    } else {
        printf("Diagonals: not computed (matrix is not square: %d != %d)\n",
               a.rows, a.cols);
    }

    print_matrix("Matrix B", &b);
    printf("Copied border cells: %d\n", border.copied_count);
    printf("Border sum: %d\n", border.border_sum);

    return 0;
}
