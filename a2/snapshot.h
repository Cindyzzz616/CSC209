#ifndef _SNAPSHOT_H_
#define _SNAPSHOT_H_

#include "ftree.h"

/*
 * A snapshot file stores an FTree in binary form. It starts with the
 * MAGIC_LEN bytes of SNAPSHOT_MAGIC (without a null terminator), followed
 * by the root node. Each node is stored as:
 *
 *   type          1 byte (a char: 'd', '-', or 'l')
 *   permissions   an int
 *   size          a long
 *   name length   an int (the number of characters in fname)
 *   name          the characters of fname, without a null terminator
 *
 * and then, only for links:
 *
 *   target length an int
 *   target        the characters of link_target, without a null terminator
 *
 * or, only for directories:
 *
 *   child count   an int (the number of nodes in contents)
 *   children      each child node, in order, stored in this same format
 */
#define SNAPSHOT_MAGIC "FTRE"
#define MAGIC_LEN 4

// Writes the FTree rooted at root to the snapshot file filename.
void save_ftree(struct TreeNode *root, const char *filename);

// Returns the FTree stored in the snapshot file filename, or NULL if
// filename is not a snapshot file.
struct TreeNode *load_ftree(const char *filename);

#endif // _SNAPSHOT_H_
