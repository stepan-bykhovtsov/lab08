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
