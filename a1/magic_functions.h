#ifndef MAGIC_FUNCTIONS_H
#define MAGIC_FUNCTIONS_H

/*
 * Identifies the type of a file by examining its first few bytes. It compares
 * the first few bytes to the magic numbers defined by the globally defined 
 * parallel arrays: names, magic, lengths. Assume these arrays are set up 
 * correctly.
 *
 * Returns 1 if the file type was recognized, 0 if unknown, -1 if the file
 * could not be opened. On success, it copies the type name (e.g. "PNG")
 * into type_name, respecting type_name_len.
 *
 * Do not use any functions from <string.h>. The purpose of this exercises is
 * to get practice working with arrays.
 */
int identify_file_type(const char *filename, char *type_name,
                       int type_name_len);

#endif
