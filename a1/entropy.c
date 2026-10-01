#include <stdio.h>
#include "entropy_functions.h"

/* Computes the entropy of the file passed as an argument and 
 * prints a message based on the entropy value.
 */

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    double overall = compute_entropy(argv[1]);
    if (overall < 0.0) {
        fprintf(stderr, "Error: cannot open %s\n", argv[1]);
        return 1;
    }

    const char *label;
    if (overall < 5.0) {
        label = "likely plain text";
    } else if (overall < 7.0) {
        label = "mixed content";
    } else {
        label = "likely compressed or encrypted";
    }
    printf("Overall entropy: %.2f bits/byte (%s)\n", overall, label);

    return 0;
}
