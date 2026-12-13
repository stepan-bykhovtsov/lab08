#include "matrix.h"
#include <stdio.h>

static void run_measurement(int rows, int cols) {
    Matrix a;
    Matrix b;
    MatrixStats stats;
    BorderResult res;
    MatrixOps fill_ops;
    MatrixOps stats_ops;
    MatrixOps border_ops;

    matrix_ops_reset(&fill_ops);
    matrix_fill_columns(&a, rows, cols, &fill_ops);

    matrix_ops_reset(&stats_ops);
    matrix_compute_stats(&a, &stats, &stats_ops);

    matrix_ops_reset(&border_ops);
    matrix_build_border(&a, &b, &res, &border_ops);

    int total_reads = fill_ops.reads + stats_ops.reads + border_ops.reads;
    int total_writes = fill_ops.writes + stats_ops.writes + border_ops.writes;
    int total_cmp = fill_ops.comparisons + stats_ops.comparisons + border_ops.comparisons;
    int total_add = fill_ops.additions + stats_ops.additions + border_ops.additions;
    int total_ops = total_reads + total_writes + total_cmp + total_add;

    printf("Size %dx%d (N=%d):\n", rows, cols, rows * cols);
    printf("  fill:   reads=%d writes=%d cmp=%d add=%d\n",
           fill_ops.reads, fill_ops.writes, fill_ops.comparisons, fill_ops.additions);
    printf("  stats:  reads=%d writes=%d cmp=%d add=%d\n",
           stats_ops.reads, stats_ops.writes, stats_ops.comparisons, stats_ops.additions);
    printf("  border: reads=%d writes=%d cmp=%d add=%d (copied=%d, border_sum=%d)\n",
           border_ops.reads, border_ops.writes, border_ops.comparisons,
           border_ops.additions, res.copied_count, res.border_sum);
    printf("  total:  reads=%d writes=%d cmp=%d add=%d sum=%d\n",
           total_reads, total_writes, total_cmp, total_add, total_ops);
}

int main(void) {
    run_measurement(3, 3);
    run_measurement(6, 6);
    run_measurement(10, 10);
    return 0;
}
