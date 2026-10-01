#include <stdio.h>
#include "hexdump_functions.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    if (hexdump(argv[1]) == -1) {
        fprintf(stderr, "Error: cannot open %s\n", argv[1]);
        return 1;
    }

    return 0;
}
