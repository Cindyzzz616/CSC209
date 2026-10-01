#include <stdio.h>
#include "findstrings_functions.h"

#define MAX_STRING 128

int find_strings(const char *filename, int min_length) {
    FILE *fp = fopen(filename, "rb");

    if (fp == NULL) {
        return -1;
    }

    int strings_printed = 0;
    int byte;
    char buffer[MAX_STRING];
    int pos = 0;

    while ((byte = fgetc(fp)) != EOF) {
        unsigned char b = byte;

        if (b >= 32 && b <= 126 && pos < MAX_STRING - 1) {
            buffer[pos] = (char)b;
            pos++;
        } else {
            if (pos >= min_length) {
                buffer[pos] = '\0';
                printf("%s\n", buffer);
                strings_printed++;
            }
            pos = 0;
        }
    }

    if (pos >= min_length) {
        buffer[pos] = '\0';
        printf("%s\n", buffer);
        strings_printed++;
    }

    fclose(fp);
    return strings_printed;
}
