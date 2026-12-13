#include "matrix.h"
#include "testing_lib/unit_tests.h"
#include <stddef.h>

#include "tests/test_helpers.c"
#include "tests/test_validation.c"
#include "tests/test_rectangular.c"
#include "tests/test_square.c"
#include "tests/test_boundary_sizes.c"
#include "tests/test_ties_negatives.c"
#include "tests/test_properties.c"
#include "tests/test_ops_bounds.c"

int main(void) {
    begin_testing();
    test_validation_and_rejection();
    test_rectangular_3x4();
    test_square_3x3_and_4x4();
    test_boundary_sizes();
    test_tie_breaking_and_negatives();
    test_all_sizes_properties();
    test_ops_and_stats_bounds();
    return end_testing();
}
