#include <stdio.h>
#include <math.h>
#include "entropy_functions.h"


double compute_entropy(const char *filename) {
    FILE *fp = fopen(filename, "rb");

    if (fp == NULL) {
        return -1.0;
    }

    int byte;
    int total_bytes = 0;
    int freq[256] = {0};
    double H = 0.0;

    while ((byte = fgetc(fp)) != EOF) {
        unsigned char b = byte;
        freq[b]++;
        total_bytes++;
    }

    fclose(fp);

    if (total_bytes == 0) {
        return 0.0;
    }

    for (int i = 0; i < 256; i++) {
        if (freq[i] == 0) {
            continue;
        }

        double p_i = (double) freq[i] / total_bytes;
        H -= p_i * log2(p_i);
    }

    return H;
}
