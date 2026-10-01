#include <stdio.h>
#include "hexdump_functions.h"

// Reminder: this function will not be graded.

int hexdump(const char *filename) {
    FILE *fp = fopen(filename, "rb");

    if (fp == NULL) {
        return -1;
    }

    unsigned long long offset = 0;
    // Keep each row's bytes for both the hex and ASCII columns.
    unsigned char bytes[16];
    int count;

    while (1) {
        count = 0;
        int byte;
        // Read up to 16 bytes, stopping early at end of file.
        while (count < 16 && (byte = fgetc(fp)) != EOF) {
            bytes[count++] = (unsigned char) byte;
        }

        // No bytes read means there are no more rows to print.
        if (count == 0) {
            break;
        }

        // Show the offset of the first byte in this row.
        printf("%08llx  ", offset);

        // Pad a short final row so the ASCII column stays aligned.
        for (int i = 0; i < 16; i++) {
            if (i < count) {
                printf("%02x ", bytes[i]);
            } else {
                printf("   ");
            }
        }

        printf(" |");
        // Display printable ASCII directly and other bytes as periods.
        for (int i = 0; i < count; i++) {
            if (bytes[i] >= 32 && bytes[i] <= 126) {
                printf("%c", bytes[i]);
            } else {
                printf(".");
            }
        }
        printf("|\n");

        // The next row starts after the bytes just printed.
        offset += (unsigned long long) count;
    }

    fclose(fp);

    return 0;
}
