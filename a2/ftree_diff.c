#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ftree.h"
#include "diff.h"
#include "snapshot.h"


int main(int argc, char **argv) {
    struct TreeNode *old_root;
    char *new_path;

    if (argc == 3) {
        old_root = generate_ftree(argv[1]);
        new_path = argv[2];
    } else if (argc == 4 && strcmp(argv[1], "-s") == 0) {
        old_root = load_ftree(argv[2]);
        new_path = argv[3];
    } else {
        fprintf(stderr, "Usage:\n\tftree_diff OLD_PATH NEW_PATH\n\tftree_diff -s SNAPSHOT NEW_PATH\n");
        return 1;
    }

    if (old_root == NULL) {
        return 1;
    }

    struct TreeNode *new_root = generate_ftree(new_path);
    if (new_root == NULL) {
        deallocate_ftree(old_root);
        return 1;
    }

    diff_ftree(old_root, new_root);

    deallocate_ftree(old_root);
    deallocate_ftree(new_root);

    return 0;
}
