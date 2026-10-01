#ifndef FINDSTRINGS_FUNCTIONS_H
#define FINDSTRINGS_FUNCTIONS_H

/*
 * Scans through the contents of filename looking for sequences of printable
 * ASCII characters that are at least min_length bytes long, printing each
 * string it finds on a separate line.
 *
 * A byte is printable if its value is between 32 and 126 inclusive (in 
 * decimal). All other byte values act as string terminators. For example, 
 * a newline character which has the decimal value 10 would not be considered
 * part of a printable string.
 *
 * Assume no single string in the input file exceeds MAX_STRING - 1 characters.
 *
 * Returns the number of strings printed, or -1 if the file could
 * not be opened.
 *
 * Do not modify this file
 */

int find_strings(const char *filename, int min_length);

#endif
