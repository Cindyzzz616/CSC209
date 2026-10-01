#include <stdio.h>
#include "magic_functions.h"

#define MAX_NAME 64

/* Prints a message about the file type of the file passed as a command line
 * argument.  Check the first few bytes of the file against the magic numbers
 * available to the program.
 */

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char type_name[MAX_NAME];
    int result = identify_file_type(argv[1], type_name, sizeof(type_name));

    if (result == -1) {
        fprintf(stderr, "Error: could not open or read %s\n", argv[1]);
        return 1;
    } else if (result == 1) {
        printf("%s: %s\n", argv[1], type_name);
    } else {
        printf("%s: unknown\n", argv[1]);
    }

    return 0;
}
