#include <stdio.h>
#include <string.h>
#include "magic_functions.h"
#include "test_helpers.h"

void check_type(int result, char *type, char *expected_type) {
    if (result == 1 && strcmp(type, expected_type) == 0) {
        printf("PASS: %s file recognized correctly\n\n", expected_type);
    } else {
        printf("FAIL: %sfile not recognized (result=%d, type=%s)\n\n", 
               expected_type, result, type);
    }    
}

int main(void) {
    char type[64];
    int result;

    // test 1
    printf("Example test 1:\n");
    printf("NORM: Using an existing jpg file with a valid magic number\n");

    result = identify_file_type("test_files/sample.jpg", type, sizeof(type));
    check_type(result, type, "JPEG");

    // test 2
    printf("Example test 2:\n");
    printf("NORM: Check a file that contains only the JPEG magic number.\n");

    const unsigned char jpeg_bytes[] = {0xFF, 0xD8, 0xFF};
    write_bytes("temp_files/only_header.jpg", jpeg_bytes, sizeof(jpeg_bytes));
    result = identify_file_type("temp_files/only_header.jpg", type, sizeof(type));
    check_type(result, type, "JPEG");

    // test 3
    printf("Example test 3:\n");
    printf("EDGE: Empty file reported as unknown\n");
    result = identify_file_type("test_files/empty.bin", type, sizeof(type));
    if (result == 0) {
        printf("PASS: empty file reported as unknown\n\n");
    } else {
        printf("FAIL: empty file not reported as unknown (result=%d, type=%s)\n\n",
               result, type);
    }

    /* Add your tests below. Use the same pattern as above. The first 3 tests   
     * that you write will be graded, but you are welcome to write more.
     */

    // my test 1
    printf("My test 1:\n");
    printf("NORM: Check a PDF file with the magic number and additional bytes\n");
    result = identify_file_type("temp_files/generated_pdf.pdf", type, sizeof(type));
    check_type(result, type, "PDF");

    // my test 2
    printf("My test 2:\n");
    printf("EDGE: Check a GIF file with the final byte missing from the magic number sequence\n");
    result = identify_file_type("temp_files/partial_match.bin", type, sizeof(type));
    if (result == 0) {
        printf("PASS: partial GIF match reported as unknown\n\n");
    } else {
        printf("FAIL: partial GIF match not reported as unknown (result=%d, type=%s)\n\n",
               result, type);
    }

    // my test 3
    printf("My test 3:\n");
    printf("EDGE: Check a ZIP file with the magic number in non-initial position\n");
    result = identify_file_type("temp_files/non_initial.bin", type, sizeof(type));
    if (result == 0) {
        printf("PASS: ZIP with non-initial magic number reported as unknown\n\n");
    } else {
        printf("FAIL: ZIP with non-initial magic number not reported as unknown (result=%d, type=%s)\n\n",
               result, type);
    }

    // additional tests
    printf("NORM: Check an existing unknown file\n");
    result = identify_file_type("test_files/unknown.bin", type, sizeof(type));
    if (result == 0) {
        printf("PASS: unknown file reported as unknown\n\n");
    } else {
        printf("FAIL: unknown file not reported as unknown (result=%d, type=%s)\n\n",
               result, type);
    }

    printf("ERROR: Should return -1 if file doesn't exist.\n");
    result = identify_file_type("test_files/nonexistent.bin", type, sizeof(type));
    if (result == -1.0) {
        printf("PASS: returned -1.0 for nonexistent file\n\n");
    } else {
        printf("FAIL: should return -1.0 for nonexistent file\n\n");
    }


    return 0;
}
