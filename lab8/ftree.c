#include <stdio.h>
#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>

#include "ftree.h"

static struct TreeNode *insert_sorted(struct TreeNode *head,
                                      struct TreeNode *new_node);
static void print_node(struct TreeNode *node, int depth);

/*
* Creates and returns a TreeNode at path with a specified name.
*/
static struct TreeNode *build_node(const char *path, const char *name) {
    struct stat stat_buf;
    if (lstat(path, &stat_buf) == -1) {
        perror("lstat");
        exit(1);
    }

    if (!S_ISREG(stat_buf.st_mode) && !S_ISDIR(stat_buf.st_mode)
            && !S_ISLNK(stat_buf.st_mode)) {
        return NULL;
    }

    struct TreeNode *node = malloc(sizeof(*node));
    if (node == NULL) {
        perror("malloc");
        exit(1);
    }
    node->fname = strdup(name);
    if (node->fname == NULL) {
        perror("strdup");
        exit(1);
    }
    node->permissions = stat_buf.st_mode & 0777;
    node->size = stat_buf.st_size;
    node->link_target = NULL;
    node->contents = NULL;
    node->next = NULL;

    if (S_ISREG(stat_buf.st_mode)) {
        node->type = '-';
        return node;
    } else if (S_ISDIR(stat_buf.st_mode)) {
        node->type = 'd';
        DIR *d_ptr = opendir(path);
        if (d_ptr == NULL) {
            perror("opendir");
            exit(1);
        }

        for (;;) {
            errno = 0;
            struct dirent *entry_ptr = readdir(d_ptr);
            if (entry_ptr == NULL) {
                if (errno != 0) {
                    perror("readdir");
                    exit(1);
                }
                break;
            }

            if (entry_ptr->d_name[0] == '.') {
                continue;
            }

            size_t path_len = strlen(path);
            size_t name_len = strlen(entry_ptr->d_name);
            if (path_len > SIZE_MAX - name_len - 2) {
                errno = ENOMEM;
                perror("malloc");
                exit(1);
            }
            char *child_path = malloc(path_len + name_len + 2);
            if (child_path == NULL) {
                perror("malloc");
                exit(1);
            }
            memcpy(child_path, path, path_len);
            child_path[path_len] = '/';
            memcpy(child_path + path_len + 1, entry_ptr->d_name, name_len + 1);

            struct TreeNode *child = build_node(child_path, entry_ptr->d_name);
            free(child_path);
            if (child != NULL) {
                node->contents = insert_sorted(node->contents, child);
            }
        }

        if (closedir(d_ptr) == -1) {
            perror("closedir");
            exit(1);
        }
        return node;
    } else if (S_ISLNK(stat_buf.st_mode)) {
        node->type = 'l';
        size_t buf_size = (size_t)node->size + 1;
        char *buffer = malloc(buf_size);
        if (buffer == NULL) {
            perror("malloc");
            exit(1);
        }

        ssize_t nbytes;
        for (;;) {
            nbytes = readlink(path, buffer, buf_size);
            if (nbytes == -1) {
                perror("readlink");
                exit(1);
            }
            if ((size_t)nbytes < buf_size) {
                break;
            }

            size_t new_buf_size = buf_size * 2;
            if (new_buf_size <= buf_size) {
                errno = ENOMEM;
                perror("realloc");
                exit(1);
            }
            char *new_buffer = realloc(buffer, new_buf_size);
            if (new_buffer == NULL) {
                perror("realloc");
                exit(1);
            }
            buffer = new_buffer;
            buf_size = new_buf_size;
        }

        buffer[nbytes] = '\0';
        node->link_target = buffer;
        return node;
    }

    return NULL;
}

/*
* Inserts a TreeNode into a linked list that is sorted by fname, and returns the head of the list.
*/
static struct TreeNode *insert_sorted(struct TreeNode *head, struct TreeNode *new_node) {
    if (new_node == NULL) {
        return head;
    }

    if (head == NULL || strcmp(new_node->fname, head->fname) < 0) {
        new_node->next = head;
        return new_node;
    }

    struct TreeNode *curr = head;
    while (curr->next != NULL
            && strcmp(curr->next->fname, new_node->fname) <= 0) {
        curr = curr->next;
    }
    new_node->next = curr->next;
    curr->next = new_node;
    return head;
}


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
    struct stat stat_buf;
    if (lstat(fname, &stat_buf) == -1) {
        if (errno == ENOENT || errno == ENOTDIR) {
            fprintf(stderr,
                    "The path (%s) does not point to an existing entry!\n",
                    fname);
            return NULL;
        }
        perror("lstat");
        exit(1);
    }

    if (!S_ISREG(stat_buf.st_mode) && !S_ISDIR(stat_buf.st_mode)
            && !S_ISLNK(stat_buf.st_mode)) {
        fprintf(stderr,
                "The path (%s) is not a regular file, directory, or link!\n",
                fname);
        return NULL;
    }

    return build_node(fname, fname);
}

/*
 * Returns the word for a TreeNode type: "dir" for 'd', "file" for '-', and
 * "link" for 'l'.
 */
const char *type_name(char type) {
    if (type == 'd') {
        return "dir";
    } else if (type == '-') {
        return "file";
    } else if (type == 'l') {
        return "link";
    } else {
        return "unknown";
    }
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
    print_node(root, 0);
}

static void print_node(struct TreeNode *node, int depth) {
    if (node == NULL) {
        return;
    }

    printf("%*s", depth * 2, "");
    if (node->type == 'd') {
        printf("===== %s (%s %03o, %ld) =====\n", node->fname,
               type_name(node->type), node->permissions, node->size);
        print_node(node->contents, depth + 1);
    } else if (node->type == 'l') {
        printf("%s (%s %03o, %ld) -> %s\n", node->fname,
               type_name(node->type), node->permissions, node->size,
               node->link_target);
    } else {
        printf("%s (%s %03o, %ld)\n", node->fname, type_name(node->type),
               node->permissions, node->size);
    }

    print_node(node->next, depth);
}


/*
 * Deallocate all dynamically-allocated memory in the FTree rooted at node.
 */
void deallocate_ftree(struct TreeNode *node) {
    if (node == NULL) {
        return;
    }

    deallocate_ftree(node->contents);
    deallocate_ftree(node->next);
    free(node->fname);
    free(node->link_target);
    free(node);
}
