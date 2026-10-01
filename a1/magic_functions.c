#include <stdio.h>
#include <stdbool.h>
#include "magic_functions.h"

/* Three parallel arrays define the magic numbers for a set of file types.
 * You should assume that these three arrays are set up correctly.
 * In the future, we would use an array of structs, but we wanted you to 
 * be able to do this assignment without needing to understand structs.
 *    - names - an array of file type names
 *    - magic - a two dimensional array where row i is an array of bytes
 *      that are the magic number for the file type in names[i]
 *    - lengths - is an array that contains the corresponding lengths of 
 *      the magic numbers. lengths[i] is the length of the magic number for
 *      the file type in names[i]
 *
 * If we change these arrays your code should still work.
 */

 # define NUM_TYPES 6
 # define MAX_LENGTH 8

static const char *names[NUM_TYPES] = {"PNG", "JPEG", "PDF", "ELF", "GIF", "ZIP"};

static const unsigned char magic[NUM_TYPES][MAX_LENGTH] = {
    {0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A},
    {0xFF, 0xD8, 0xFF},
    {0x25, 0x50, 0x44, 0x46},
    {0x7F, 0x45, 0x4C, 0x46},
    {0x47, 0x49, 0x46, 0x38},
    {0x50, 0x4B, 0x03, 0x04},
};

static const int lengths[NUM_TYPES] = {8, 3, 4, 4, 4, 4};

int identify_file_type(const char *filename, char *type_name, int type_name_len) {
    // Complete this function
    // Remove the next 3 lines when you start implementing.  They 
    // are there to silence unused variable compiler warnings.
    (void)names;
    (void)magic;
    (void)lengths;

    return 0;
}
