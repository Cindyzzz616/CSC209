#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ftree.h"
#include "snapshot.h"


int main(int argc, char **argv) {
    struct TreeNode *root;

    if (argc == 2) {
        root = generate_ftree(argv[1]);
    } else if (argc == 3 && strcmp(argv[1], "-s") == 0) {
        root = load_ftree(argv[2]);
    } else {
        fprintf(stderr, "Usage:\n\tprint_ftree PATH\n\tprint_ftree -s SNAPSHOT\n");
        return 1;
    }

    if (root == NULL) {
        return 1;
    }

    print_ftree(root);

    deallocate_ftree(root);

    return 0;
}
