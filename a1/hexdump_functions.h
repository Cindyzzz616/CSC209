#ifndef HEXDUMP_FUNCTIONS_H
#define HEXDUMP_FUNCTIONS_H

/*
 * Prints a hex dump of filename to stdout, 16 bytes per row.
 * Each row shows the byte offset, hex values, and ASCII representation.
 * (See the handout for the layout and examples.)
 *
 * Returns 0 on success, -1 if the file could not be opened.
 */
int hexdump(const char *filename);

#endif
