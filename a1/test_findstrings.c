#include <stdio.h>
#include "findstrings_functions.h"
#include "test_helpers.h"

void check_result(int result, int expected_result, int length) {
    if (result == expected_result) {
        printf("PASS: found %d strings with min_length %d \n\n", result, length);
    } else {
        printf("FAIL: expected %d strings, got %d\n\n", expected_result, result);
    }
}

int main(void) {
    int result;

    const unsigned char simple_data[] = {
        0xDE, 0xAD, 'h', 'e', 'l', 'l', 'o', 0x00,
        0xFF, 0x01, 'w', 'o', 'r', 'l', 'd', 0x00,
        0xBE, 0xEF, 'a', 'b', 'c', 0x10, 0x00, 0xFF,
        't', 'e', 's', 't', 0x08
    };

    // test 1
    printf("Example test 1: \n");
    printf("NORM: strings1.bin contains 'hello', 'world', and 'test' with min_length 4\n");
    write_bytes("temp_files/strings1.bin", simple_data, sizeof(simple_data));
    result = find_strings("temp_files/strings1.bin", 4);
    check_result(result, 3, 4);


    /* Add your tests below following the pattern above. The first three tests
     * that you write will be graded, but you are welcome to add more.
     */

    // my test 1
    printf("My test 1:\n");
    printf("NORM: file contains both printable and unprintable strings with new line character and null terminator, with min_length 3\n");
    result = find_strings("temp_files/normal_strings.bin", 3);
    check_result(result, 4, 3);

    // my test 2
    printf("My test 2:\n");
    printf("EDGE: file does not contain printable strings\n");
    result = find_strings("temp_files/no_printable.bin", 2);
    check_result(result, 0, 2);

    // my test 3
    printf("My test 3:\n");
    printf("EDGE: file only contains a printable run with maximum allowed length\n");
    result = find_strings("temp_files/max_length.bin", 2);
    check_result(result, 1, 2);

    // additional tests
    printf("Additional tests:\n\n");

    printf("ERROR: non-existent file\n");
    result = find_strings("temp_files/nonexistent.bin", 3);
    check_result(result, -1, 3);

    printf("EDGE: empty file\n");
    result = find_strings("test_files/empty.bin", 3);
    check_result(result, 0, 3);

    return 0;
}
