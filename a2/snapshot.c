#include <stdio.h>
// Add your system includes here.

#include "snapshot.h"


/*
 * Writes the FTree rooted at root to the snapshot file filename.
 */
void save_ftree(struct TreeNode *root, const char *filename) {

    // Your implementation here.

    // Hint: write a recursive helper function that takes a TreeNode and
    // the FILE * to write it to. Write each field separately, in the order
    // described in snapshot.h. Do not fwrite a whole struct TreeNode: think
    // about what would be stored in the file for its pointer fields.

}


/*
 * Returns the FTree stored in the snapshot file filename.
 *
 * Use the following if filename does not start with SNAPSHOT_MAGIC and return NULL:
 * fprintf(stderr, "The file (%s) is not a snapshot!\n", filename);
 *
 * Use the following if the snapshot ends early or contains an invalid type,
 * and exit with status 1:
 * fprintf(stderr, "The snapshot is corrupt!\n");
 */
struct TreeNode *load_ftree(const char *filename) {

    // Your implementation here.

    // Hint: write a recursive helper function that reads one node (and
    // everything it contains) and returns it. Fields must be read in the
    // same order they were written. The names in a snapshot are not
    // null-terminated, so you need to add the terminator yourself.

    return NULL;
}
