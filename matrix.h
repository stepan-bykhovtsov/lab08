#ifndef LAB08_MATRIX_H
#define LAB08_MATRIX_H

#define MATRIX_MAX_ROWS 10
#define MATRIX_MAX_COLS 10

typedef struct {
    int rows;
    int cols;
    int data[MATRIX_MAX_ROWS][MATRIX_MAX_COLS];
} Matrix;

typedef struct {
    int row_sums[MATRIX_MAX_ROWS];
    int col_sums[MATRIX_MAX_COLS];
    int max_row_sum_idx;
    int max_col_sum_idx;
    int max_val;
    int max_row;
    int max_col;
    int is_square;
    int main_diag_sum;
    int sec_diag_sum;
} MatrixStats;

typedef struct {
    int copied_count;
    int border_sum;
} BorderResult;

typedef struct {
    int reads;
    int writes;
    int comparisons;
    int additions;
} MatrixOps;

/**
 * Purpose:
 *   Checks whether active matrix dimensions fit within the fixed 10x10 capacity.
 * Parameters:
 *   rows - candidate number of active rows.
 *   cols - candidate number of active columns.
 * Preconditions:
 *   None.
 * Postconditions:
 *   No state is modified.
 * Returns:
 *   1 if 1 <= rows <= MATRIX_MAX_ROWS and 1 <= cols <= MATRIX_MAX_COLS; 0 otherwise.
 */
int matrix_validate_dims(int rows, int cols);

/**
 * Purpose:
 *   Resets all operation counters in a MatrixOps struct to zero.
 * Parameters:
 *   ops - pointer to the operation counter struct to reset (may be NULL).
 * Preconditions:
 *   If ops is non-NULL, it points to a valid MatrixOps object.
 * Postconditions:
 *   If ops is non-NULL, reads, writes, comparisons, and additions are all 0.
 * Returns:
 *   None.
 */
void matrix_ops_reset(MatrixOps *ops);

/**
 * Purpose:
 *   Fills matrix A of active dimensions rows x cols with consecutive integers
 *   starting from 1, ordered column-by-column top-to-bottom, moving left-to-right.
 * Parameters:
 *   a    - pointer to destination Matrix to initialize and fill.
 *   rows - active row count (must satisfy 1 <= rows <= MATRIX_MAX_ROWS).
 *   cols - active column count (must satisfy 1 <= cols <= MATRIX_MAX_COLS).
 *   ops  - optional operation counter to accumulate writes (may be NULL).
 * Preconditions:
 *   a != NULL and matrix_validate_dims(rows, cols) == 1.
 * Postconditions:
 *   On success: a->rows == rows, a->cols == cols, and for all 0 <= i < rows,
 *   0 <= j < cols, a->data[i][j] == j * rows + i + 1. If ops != NULL,
 *   ops->writes is incremented by rows * cols.
 *   On failure: *a and *ops are left unmodified.
 * Returns:
 *   1 on success; 0 if a is NULL or dimensions are invalid.
 */
int matrix_fill_columns(Matrix *a, int rows, int cols, MatrixOps *ops);

/**
 * Purpose:
 *   Computes general statistics over the active region of matrix A:
 *   all row sums, all column sums, indices of max row/col sums (smaller index
 *   on tie), global maximum value and its 0-based coordinates (first occurrence
 *   in row-major order), and main/secondary diagonal sums when A is square.
 * Parameters:
 *   a     - pointer to source Matrix (read-only).
 *   stats - pointer to output MatrixStats struct.
 *   ops   - optional operation counter to accumulate reads, comparisons, and
 *           additions (may be NULL).
 * Preconditions:
 *   a != NULL, stats != NULL, and matrix_validate_dims(a->rows, a->cols) == 1.
 * Postconditions:
 *   On success: stats->row_sums[0..a->rows-1] and stats->col_sums[0..a->cols-1]
 *   contain exact active-region sums; max_row_sum_idx and max_col_sum_idx hold
 *   the smallest 0-based indices of maximum sums; max_val, max_row, max_col
 *   hold the maximum element and its first row-major coordinates; if
 *   a->rows == a->cols, is_square == 1 and main_diag_sum / sec_diag_sum hold
 *   diagonal sums (center included in each for odd n), otherwise is_square == 0
 *   and diagonal sums are 0. *a is untouched.
 *   On failure: *stats and *a are unchanged.
 * Returns:
 *   1 on success; 0 if pointers are NULL or a->rows / a->cols are invalid.
 */
int matrix_compute_stats(const Matrix *a, MatrixStats *stats, MatrixOps *ops);

/**
 * Purpose:
 *   Builds matrix B from matrix A by copying only the border cells of A's
 *   active region into B and setting all interior cells of B to 0. Also counts
 *   copied border cells without double-counting and computes their sum.
 * Parameters:
 *   a   - pointer to source Matrix (read-only).
 *   b   - pointer to destination Matrix (must not alias a).
 *   res - pointer to output BorderResult receiving copied_count and border_sum.
 *   ops - optional operation counter to accumulate reads, writes, comparisons,
 *         and additions (may be NULL).
 * Preconditions:
 *   a != NULL, b != NULL, res != NULL, a != b, and
 *   matrix_validate_dims(a->rows, a->cols) == 1.
 * Postconditions:
 *   On success: b->rows == a->rows, b->cols == a->cols (checked against
 *   capacity before writing to b); border cells (i == 0 || i == rows - 1 ||
 *   j == 0 || j == cols - 1) equal a->data[i][j], interior cells equal 0;
 *   res->copied_count equals the exact number of unique border cells;
 *   res->border_sum equals the sum of those border cells; *a is unchanged.
 *   On failure: *a, *b, and *res are unchanged.
 * Returns:
 *   1 on success; 0 if any pointer is NULL, a == b, or dimensions exceed capacity.
 */
int matrix_build_border(const Matrix *a, Matrix *b, BorderResult *res, MatrixOps *ops);

#endif
