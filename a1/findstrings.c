#include <stdio.h>
#include <stdlib.h>
#include "findstrings_functions.h"

/* Calls find_strings to print the strings that are at least min_length long
 * in filename.  filename and min_length are command line arguments to the 
 * program.
 */

int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Usage: %s <filename> [min_length]\n", argv[0]);
        return 1;
    }

    // default minimum length is 4
    int min_length = 4;
    if (argc == 3) {
        // convert the argument to an int
        min_length = atoi(argv[2]);

        if (min_length <= 0) {
            fprintf(stderr, "Error: min_length must be a positive integer\n");
            return 1;
        }
    }

    if (find_strings(argv[1], min_length) == -1) {
        fprintf(stderr, "Error: cannot open %s\n", argv[1]);
        return 1;
    }

    return 0;
}
