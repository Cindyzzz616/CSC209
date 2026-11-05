#include <stdio.h>
// Add your system includes here.

#include "diff.h"


/*
 * Compares the FTree old_root with the FTree new_root and prints one line
 * for each difference found. Returns the number of lines printed.
 *
 * The only print statements that you may use are:
 * printf("+ %s\n", path)
 * printf("- %s\n", path)
 * printf("~ %s (%s %03o -> %s %03o)\n", path, type_name(old type), old permissions, type_name(new type), new permissions)
 * printf("~ %s (size %ld -> %ld)\n", path, old size, new size)
 * printf("~ %s (target %s -> %s)\n", path, old link target, new link target)
 */
int diff_ftree(struct TreeNode *old_root, struct TreeNode *new_root) {

    // Your implementation here.

    // Hint: write two recursive helper functions that call each other.
    //
    // The first compares two TreeNodes that are at the same path and
    // prints the lines for any differences between them. If they are both
    // directories, it calls the second helper to compare their contents.
    //
    // The second walks two sorted lists of TreeNodes at the same time.
    // At each step, compare the names at the front of the two lists:
    // the smaller name is only in one tree, and equal names are in both.
    // Only advance the list (or lists) whose front node you have handled.
    //
    // To call a function before its definition, declare its prototype
    // near the top of the file.

    return 0;
}
