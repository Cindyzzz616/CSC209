#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "diff.h"

static int compare_nodes(struct TreeNode *old_node, struct TreeNode *new_node,
                         const char *path);
static int compare_lists(struct TreeNode *old_node, struct TreeNode *new_node,
                         const char *parent_path);

static char *make_path(const char *parent_path, const char *name) {
    size_t parent_len = strlen(parent_path);
    size_t name_len = strlen(name);
    int root_parent = strcmp(parent_path, "..") == 0;
    size_t prefix_len = root_parent ? 0 : parent_len;
    size_t separator_len = root_parent ? 0 : 1;

    if (name_len > SIZE_MAX - separator_len - 1
            || prefix_len > SIZE_MAX - name_len - separator_len - 1) {
        errno = ENOMEM;
        perror("malloc");
        exit(1);
    }

    char *path = malloc(prefix_len + separator_len + name_len + 1);
    if (path == NULL) {
        perror("malloc");
        exit(1);
    }

    if (prefix_len != 0) {
        memcpy(path, parent_path, prefix_len);
        path[prefix_len] = '/';
    }
    memcpy(path + prefix_len + separator_len, name, name_len + 1);
    return path;
}

static int compare_nodes(struct TreeNode *old_node, struct TreeNode *new_node,
                         const char *path) {
    int differences = 0;

    if (old_node->type != new_node->type
            || old_node->permissions != new_node->permissions) {
        printf("~ %s (%s %03o -> %s %03o)\n", path,
               type_name(old_node->type), old_node->permissions,
               type_name(new_node->type), new_node->permissions);
        differences++;
        if (old_node->type != new_node->type) {
            return differences;
        }
    }

    if (old_node->type == '-') {
        if (old_node->size != new_node->size) {
            printf("~ %s (size %ld -> %ld)\n", path, old_node->size,
                   new_node->size);
            differences++;
        }
    } else if (old_node->type == 'l') {
        if (strcmp(old_node->link_target, new_node->link_target) != 0) {
            printf("~ %s (target %s -> %s)\n", path, old_node->link_target,
                   new_node->link_target);
            differences++;
        }
    } else if (old_node->type == 'd') {
        differences += compare_lists(old_node->contents, new_node->contents,
                                     path);
    }

    return differences;
}

static int compare_lists(struct TreeNode *old_node, struct TreeNode *new_node,
                         const char *parent_path) {
    int differences = 0;

    while (old_node != NULL || new_node != NULL) {
        if (old_node == NULL) {
            char *path = make_path(parent_path, new_node->fname);
            printf("+ %s\n", path);
            free(path);
            differences++;
            new_node = new_node->next;
        } else if (new_node == NULL) {
            char *path = make_path(parent_path, old_node->fname);
            printf("- %s\n", path);
            free(path);
            differences++;
            old_node = old_node->next;
        } else {
            int order = strcmp(old_node->fname, new_node->fname);
            if (order < 0) {
                char *path = make_path(parent_path, old_node->fname);
                printf("- %s\n", path);
                free(path);
                differences++;
                old_node = old_node->next;
            } else if (order > 0) {
                char *path = make_path(parent_path, new_node->fname);
                printf("+ %s\n", path);
                free(path);
                differences++;
                new_node = new_node->next;
            } else {
                char *path = make_path(parent_path, old_node->fname);
                differences += compare_nodes(old_node, new_node, path);
                free(path);
                old_node = old_node->next;
                new_node = new_node->next;
            }
        }
    }

    return differences;
}

/*
 * Compares the FTree old_root with the FTree new_root and prints one line
 * for each difference found. Returns the number of lines printed.
 */
int diff_ftree(struct TreeNode *old_root, struct TreeNode *new_root) {
    if (old_root == NULL && new_root == NULL) {
        return 0;
    }
    if (old_root == NULL) {
        printf("+ ..\n");
        return 1;
    }
    if (new_root == NULL) {
        printf("- ..\n");
        return 1;
    }

    return compare_nodes(old_root, new_root, "..");
}
