#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "snapshot.h"

static void write_bytes(FILE *file, const void *data, size_t size) {
    if (fwrite(data, 1, size, file) != size) {
        if (ferror(file) == 0) {
            errno = EIO;
        }
        perror("fwrite");
        exit(1);
    }
}

static int string_length(const char *string) {
    size_t length = strlen(string);
    if (length > INT_MAX) {
        errno = EOVERFLOW;
        perror("snapshot string length");
        exit(1);
    }
    return (int)length;
}

static int child_count(struct TreeNode *child) {
    int count = 0;
    for (; child != NULL; child = child->next) {
        if (count == INT_MAX) {
            errno = EOVERFLOW;
            perror("snapshot child count");
            exit(1);
        }
        count++;
    }
    return count;
}

static void write_node(FILE *file, struct TreeNode *node) {
    if (node == NULL || (node->type != 'd' && node->type != '-'
                         && node->type != 'l')
            || node->fname == NULL) {
        errno = EINVAL;
        perror("save_ftree");
        exit(1);
    }

    int name_len = string_length(node->fname);
    write_bytes(file, &node->type, sizeof(node->type));
    write_bytes(file, &node->permissions, sizeof(node->permissions));
    write_bytes(file, &node->size, sizeof(node->size));
    write_bytes(file, &name_len, sizeof(name_len));
    write_bytes(file, node->fname, (size_t)name_len);

    if (node->type == 'l') {
        if (node->link_target == NULL) {
            errno = EINVAL;
            perror("save_ftree");
            exit(1);
        }
        int target_len = string_length(node->link_target);
        write_bytes(file, &target_len, sizeof(target_len));
        write_bytes(file, node->link_target, (size_t)target_len);
    } else if (node->type == 'd') {
        int count = child_count(node->contents);
        write_bytes(file, &count, sizeof(count));
        for (struct TreeNode *child = node->contents; child != NULL;
             child = child->next) {
            write_node(file, child);
        }
    }
}

/*
 * Writes the FTree rooted at root to the snapshot file filename.
 */
void save_ftree(struct TreeNode *root, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        perror("fopen");
        exit(1);
    }

    write_bytes(file, SNAPSHOT_MAGIC, MAGIC_LEN);
    write_node(file, root);

    if (fclose(file) == EOF) {
        perror("fclose");
        exit(1);
    }
}

static void corrupt_snapshot(void) {
    fprintf(stderr, "The snapshot is corrupt!\n");
    exit(1);
}

static void read_bytes(FILE *file, void *data, size_t size,
                       uintmax_t *remaining) {
    if ((uintmax_t)size > *remaining) {
        corrupt_snapshot();
    }
    if (fread(data, 1, size, file) != size) {
        if (ferror(file) != 0) {
            perror("fread");
            exit(1);
        }
        corrupt_snapshot();
    }
    *remaining -= (uintmax_t)size;
}

static char *read_string(FILE *file, int length, uintmax_t *remaining) {
    if (length < 0 || (uintmax_t)length > *remaining) {
        corrupt_snapshot();
    }

    char *string = malloc((size_t)length + 1);
    if (string == NULL) {
        perror("malloc");
        exit(1);
    }
    read_bytes(file, string, (size_t)length, remaining);
    if (memchr(string, '\0', (size_t)length) != NULL) {
        corrupt_snapshot();
    }
    string[length] = '\0';
    return string;
}

static struct TreeNode *read_node(FILE *file, uintmax_t *remaining) {
    struct TreeNode *node = calloc(1, sizeof(*node));
    if (node == NULL) {
        perror("calloc");
        exit(1);
    }

    read_bytes(file, &node->type, sizeof(node->type), remaining);
    if (node->type != 'd' && node->type != '-' && node->type != 'l') {
        corrupt_snapshot();
    }
    read_bytes(file, &node->permissions, sizeof(node->permissions), remaining);
    read_bytes(file, &node->size, sizeof(node->size), remaining);

    int name_len;
    read_bytes(file, &name_len, sizeof(name_len), remaining);
    node->fname = read_string(file, name_len, remaining);

    if (node->type == 'l') {
        int target_len;
        read_bytes(file, &target_len, sizeof(target_len), remaining);
        node->link_target = read_string(file, target_len, remaining);
    } else if (node->type == 'd') {
        int count;
        read_bytes(file, &count, sizeof(count), remaining);
        if (count < 0) {
            corrupt_snapshot();
        }

        struct TreeNode **tail = &node->contents;
        for (int i = 0; i < count; i++) {
            *tail = read_node(file, remaining);
            tail = &(*tail)->next;
        }
    }

    return node;
}

/*
 * Returns the FTree stored in the snapshot file filename.
 */
struct TreeNode *load_ftree(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("fopen");
        exit(1);
    }

    struct stat stat_buf;
    if (fstat(fileno(file), &stat_buf) == -1) {
        perror("fstat");
        exit(1);
    }
    if (stat_buf.st_size < 0) {
        corrupt_snapshot();
    }

    uintmax_t remaining = (uintmax_t)stat_buf.st_size;
    char magic[MAGIC_LEN];
    size_t magic_read = fread(magic, 1, MAGIC_LEN, file);
    if (magic_read != MAGIC_LEN) {
        if (ferror(file) != 0) {
            perror("fread");
            exit(1);
        }
        if (fclose(file) == EOF) {
            perror("fclose");
            exit(1);
        }
        fprintf(stderr, "The file (%s) is not a snapshot!\n", filename);
        return NULL;
    }
    remaining -= MAGIC_LEN;
    if (memcmp(magic, SNAPSHOT_MAGIC, MAGIC_LEN) != 0) {
        if (fclose(file) == EOF) {
            perror("fclose");
            exit(1);
        }
        fprintf(stderr, "The file (%s) is not a snapshot!\n", filename);
        return NULL;
    }

    struct TreeNode *root = read_node(file, &remaining);
    if (remaining != 0) {
        corrupt_snapshot();
    }
    if (fclose(file) == EOF) {
        perror("fclose");
        exit(1);
    }
    return root;
}
