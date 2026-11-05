#ifndef _DIFF_H_
#define _DIFF_H_

#include "ftree.h"

/*
 * Compares the FTree old_root with the FTree new_root and prints one line
 * for each difference found. The names of the two roots are not compared.
 *
 * Returns the number of lines printed (0 if the trees are the same).
 */
int diff_ftree(struct TreeNode *old_root, struct TreeNode *new_root);

#endif // _DIFF_H_
