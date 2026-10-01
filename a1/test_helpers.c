#include <stdio.h>

/* Writes len bytes from the array bytes found in bytes to the file specified
 * by path. The file is created if it does not exist and is overwritten if it
 * does exist.
 */

void write_bytes(const char *path, const unsigned char *bytes, int len) {
    FILE *fp = fopen(path, "wb");
    if (!fp) {
        fprintf(stderr, "Error: could not create %s\n", path);
        return;
    }
    if (len > 0) {
        fwrite(bytes, 1, len, fp);
    }
    fclose(fp);
    printf("Created %s\n", path);
}