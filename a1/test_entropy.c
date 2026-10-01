#include <math.h>
#include <stdio.h>
#include "entropy_functions.h"
#include "test_helpers.h"

#define EPSILON 0.01

/* Floating point numbers should not be compared for equality because they
 * cannot always be represented precisely in a finite number of bits and
 * small rounding errors can arise during arithmetic operations. Here we
 * provide a function to test if two floating point numbers are close enough.
 */
static int close_enough(double a, double b) {
    return fabs(a - b) < EPSILON;
}

void check_result(double result, double expected) {
    if (close_enough(result, expected)) {
        printf("PASS: compute_entropy returned %.3f and %.3f was expected\n\n", 
                result, expected);
    } else {
        printf("FAIL: expected %.3f but %.3f was returned\n\n", 
                expected, result);
    }
}
int main(void) {
    double entropy;

    // test 1
    printf("Example test 1: Non existent file\n");
    printf("ERROR: Should return -1 if file doesn't exist.\n");
    entropy = compute_entropy("test_files/nonexistent.bin");
    if (entropy == -1.0) {
        printf("PASS: compute_entropy returned -1.0 for nonexistent file\n\n");
    } else {
        printf("FAIL: compute_entropy should return -1.0 for nonexistent file\n\n");
    }

    // test 2
    printf("Example test 2: \n");
    printf("EDGE: an empty file has no bytes, so entropy is defined as 0.0\n");
    entropy = compute_entropy("test_files/empty.bin");
    if (close_enough(entropy, 0.0)) {
        printf("PASS: compute_entropy returned 0.0 for empty file\n\n");
    } else {
        printf("FAIL: expected 0.0 for empty file, got %f\n\n", entropy);
    }


    // test 3
    const unsigned char all_ones[64] = {
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
    };
    printf("Example test 3: \n");
    printf("NORM: A file using a single repeated byte value has zero entropy\n");
    write_bytes("temp_files/ones.bin", all_ones, sizeof(all_ones));

    entropy = compute_entropy("temp_files/ones.bin");
    check_result(entropy, 0.0);


    /* Add your tests below following the pattern above. The first three tests
     * that you write will be graded, but you are welcome to add more.
     */

    // my test 1
    printf("My test 1:\n");
    printf("NORM: A plain text file has entropy below 5.0\n");

    entropy = compute_entropy("temp_files/plain.txt");
    if (entropy < 5.0 && entropy >= 0.0) {
        printf("PASS: entropy is %f for a plain text file, which is less than 5.0\n\n", entropy);
    } else {
        printf("FAIL: expected entropy to be less than 5.0 for a plain text file, got %f\n\n", entropy);
    }

    // my test 2
    printf("My test 2:\n");
    printf("EDGE: A file with every value from 0 to 255 represented once\n");

    entropy = compute_entropy("temp_files/every_value.bin");
    check_result(entropy, 8.0);

    // my test 3
    printf("My test 3:\n");
    printf("EDGE: A file with the same number of zeros and ones\n");

    entropy = compute_entropy("temp_files/half_half.bin");
    check_result(entropy, 1.0);

    return 0;
}
