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
    FILE *fp = fopen(filename, "rb");

    if (fp == NULL) {
        return -1;
    }

    
    for (int i = 0; i < NUM_TYPES; i++) {
        int byte;
        bool match = true;

        rewind(fp);

        for (int j = 0; j < lengths[i]; j++) {
            byte = fgetc(fp);
            if (byte == EOF) {
                match = false;
                break;
            }

            unsigned char b = byte;
            if (magic[i][j] != b) {
                match = false;
                break;
            }
        }

        if (match) {

            int pos = 0;
            if (type_name != NULL && type_name_len > 0) {
                while(names[i][pos] != '\0' && pos < type_name_len - 1) {
                    type_name[pos] = names[i][pos];
                    pos++;
                }
                type_name[pos] = '\0';
            }
            fclose(fp);
            return 1;
        }
    }

    if (type_name != NULL && type_name_len > 0) {
        type_name[0] = '\0';
    }
    
    fclose(fp);
    return 0;
}
