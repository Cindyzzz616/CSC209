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

    // files for test_entropy
    unsigned char plain_text[] = "This is a plain text file.\n";
    write_bytes("temp_files/plain.txt", plain_text, sizeof(plain_text));

    unsigned char every_value[256];
    for (int i = 0x00; i <= 0xFF; i++) {
        every_value[i] = i;
    }
    write_bytes("temp_files/every_value.bin", every_value, sizeof(every_value));

    unsigned char half_half[] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01};
    write_bytes("temp_files/half_half.bin", half_half, sizeof(half_half));

    // files for test_magic
    unsigned char generated_pdf[] = {0x25, 0x50, 0x44, 0x46};
    write_bytes("temp_files/generated_pdf.pdf", generated_pdf, sizeof(generated_pdf));

    unsigned char partial_match[] = {0x47, 0x49, 0x46};
    write_bytes("temp_files/partial_match.bin", partial_match, sizeof(partial_match));

    unsigned char non_initial[] = {0x89, 0x00, 0x50, 0x4B, 0x03, 0x04};
    write_bytes("temp_files/non_initial.bin", non_initial, sizeof(non_initial));

    // files for test_findstrings
    unsigned char normal_strings[] = {
        'n', 'e', 'v', 'e', 'r', 0x19, 0x00, 
        'g', 'o', 'n', 'n', 'a', '\n',
        'g', 'i', 'v', 'e', 0x7F, 0xFF, 0x8F,
        'y', 'o', 'u', '\0', 0x12, 0x10,
        'u', 'p', 0x05};
    write_bytes("temp_files/normal_strings.bin", normal_strings, sizeof(normal_strings));

    unsigned char no_printable[] = {0x03, 0x1B, 0x00, 0x7F, 0xA6, 0x10, 0xFF, 0x08, 0x92, 0x0A};
    write_bytes("temp_files/no_printable.bin", no_printable, sizeof(no_printable));

    unsigned char max_length[127];
    for (int i = 0; i < 127; i++) {
        max_length[i] = 'a';
    }
    write_bytes("temp_files/max_length.bin", max_length, sizeof(max_length));

    return 0;
}
