#include <stdio.h>
#include <stdlib.h>

#include "ftree.h"
#include "snapshot.h"


int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage:\n\tftree_save PATH SNAPSHOT\n");
        return 1;
    }

    struct TreeNode *root = generate_ftree(argv[1]);
    if (root == NULL) {
        return 1;
    }

    save_ftree(root, argv[2]);

    deallocate_ftree(root);

    return 0;
}
