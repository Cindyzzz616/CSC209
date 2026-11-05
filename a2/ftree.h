#ifndef _FTREE_H_
#define _FTREE_H_

/*
 * Data structure for storing information about a single file.
 *
 * For directories, contents is the linked list of files in the directory,
 * sorted by name in strcmp order. For regular files and links, contents
 * is NULL. next is the next file in the same directory (or NULL).
 */
struct TreeNode {
    char *fname;                 // the file's name (not its full path)
    int permissions;             // e.g., 0644
    char type;                   // 'd' (directory), '-' (regular file), or 'l' (link)

    long size;                   // st_size from lstat. For a link, the length of its target path.

    char *link_target;           // For links: the path the link refers to. NULL otherwise.

    struct TreeNode *contents;   // For directories
    struct TreeNode *next;
};


/*
 * An FTree is a dynamically allocated tree structure that contains
 * information about the files in a file system. An FTree is represented by
 * a single TreeNode which is the root of the tree.
 */

// Returns the FTree rooted at the path fname, or NULL if fname does not exist
// or is not a regular file, directory, or link.
struct TreeNode *generate_ftree(const char *fname);

// Prints the TreeNodes encountered on a preorder traversal of an FTree.
void print_ftree(struct TreeNode *root);

// Deallocates all dynamically allocated memory in the FTree rooted at root.
void deallocate_ftree(struct TreeNode *root);

// Returns the word for a TreeNode type: "dir" for 'd', "file" for '-', and
// "link" for 'l'.
const char *type_name(char type);

#endif // _FTREE_H_
