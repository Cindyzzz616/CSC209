#include <stdio.h>
#include "test_helpers.h"

/*
 * Helper program for creating binary test files.
 * Modify this file to generate the test cases you need.
 *
 * Uses write_bytes() from test_helpers.c, the same function your test
 * programs use, so it has to be compiled in here too.
 *
 * Compile and run:
 *   gcc -Wall -Werror -g -o generate generate_test_file.c test_helpers.c
 *   ./generate
 */

int main(void) {
    /* Example: a file that begins with the PNG magic bytes */
    unsigned char fake_png[] = {0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A};
    write_bytes("temp_files/my_png.bin", fake_png, sizeof(fake_png));

    /* Example: a file containing a short string surrounded by non-printable bytes */
    unsigned char short_string[] = {0xFF, 0x00, 'h', 'i', 0xDE, 0xAD};
    write_bytes("temp_files/my_short.bin", short_string, sizeof(short_string));

    /* Add your own test files below */

    return 0;
}
