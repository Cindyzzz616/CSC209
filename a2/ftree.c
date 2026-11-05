#include <stdio.h>
// Add your system includes here.

#include "ftree.h"


/*
 * Returns the FTree rooted at the path fname.
 *
 * Use the following if the file fname doesn't exist and return NULL:
 * fprintf(stderr, "The path (%s) does not point to an existing entry!\n", fname);
 *
 * Use the following if fname is not a regular file, directory, or link and return NULL:
 * fprintf(stderr, "The path (%s) is not a regular file, directory, or link!\n", fname);
 */
struct TreeNode *generate_ftree(const char *fname) {

    // Your implementation here.

    // Hint: write a recursive helper function that takes two strings: the
    // path to a file (which you need for lstat, opendir, and readlink) and
    // the name to store in its TreeNode. For the root, both are fname. For
    // a file named "util.c" in the directory "proj/src", the path is
    // "proj/src/util.c" and the name is "util.c".

    // Hint: write a second helper function that inserts a TreeNode into a
    // linked list that is sorted by fname, and returns the head of the list.
    // Test it on its own before you use it here.

    return NULL;
}


/*
 * Returns the word for a TreeNode type: "dir" for 'd', "file" for '-', and
 * "link" for 'l'.
 */
const char *type_name(char type) {

    // Your implementation here.

    return "";
}


/*
 * Prints the TreeNodes encountered on a preorder traversal of an FTree.
 *
 * The only print statements that you may use in this function are:
 * printf("%*s", depth * 2, "")
 * printf("===== %s (%s %03o, %ld) =====\n", root->fname, type_name(root->type), root->permissions, root->size)
 * printf("%s (%s %03o, %ld)\n", root->fname, type_name(root->type), root->permissions, root->size)
 * printf("%s (%s %03o, %ld) -> %s\n", root->fname, type_name(root->type), root->permissions, root->size, root->link_target)
 */
void print_ftree(struct TreeNode *root) {

    // Here's a trick for remembering what depth (in the tree) you're at
    // and printing 2 * that many spaces at the beginning of the line.
    static int depth = 0;
    printf("%*s", depth * 2, "");

    // Your implementation here.
}


/*
 * Deallocate all dynamically-allocated memory in the FTree rooted at node.
 */
void deallocate_ftree(struct TreeNode *node) {

    // Your implementation here.

}
