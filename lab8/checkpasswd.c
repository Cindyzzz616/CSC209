#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_PASSWORD 10

#define SUCCESS "Password verified\n"
#define INVALID "Invalid password\n"
#define NO_USER "No such user\n"

static int read_line(char *buffer, size_t capacity, size_t *length)
{
    size_t count = 0;
    int too_long = 0;
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (ch == '\r') {
            int next = getchar();
            if (next != '\n' && next != EOF) {
                ungetc(next, stdin);
            }
            break;
        }
        if (count < capacity) {
            buffer[count++] = (char)ch;
        } else {
            too_long = 1;
        }
    }

    if (ch == EOF && ferror(stdin)) {
        return -1;
    }
    if (ch == EOF && count == 0 && !too_long) {
        return -1;
    }
    if (too_long) {
        return 0;
    }

    if (count > 0 && buffer[count - 1] == '\r') {
        count--;
    }
    *length = count;
    return 1;
}

static int write_all(int fd, const char *buffer, size_t length)
{
    size_t written = 0;

    while (written < length) {
        ssize_t result = write(fd, buffer + written, length - written);
        if (result < 0) {
            if (errno == EINTR) {
                continue;
            }
            return -1;
        }
        if (result == 0) {
            errno = EIO;
            return -1;
        }
        written += (size_t)result;
    }
    return 0;
}

int main(void)
{
    char user_id[MAX_PASSWORD + 1];
    char password[MAX_PASSWORD + 1];
    char user_chunk[MAX_PASSWORD] = {0};
    char password_chunk[MAX_PASSWORD] = {0};
    size_t user_length;
    size_t password_length;
    int input_result;

    input_result = read_line(user_id, MAX_PASSWORD, &user_length);
    if (input_result < 0) {
        fprintf(stderr, "Error: could not read user id from stdin\n");
        return 1;
    }
    if (input_result == 0) {
        printf("%s", NO_USER);
        return 0;
    }

    input_result = read_line(password, MAX_PASSWORD, &password_length);
    if (input_result < 0) {
        fprintf(stderr, "Error: could not read password from stdin\n");
        return 1;
    }
    if (input_result == 0) {
        printf("%s", INVALID);
        return 0;
    }

    memcpy(user_chunk, user_id, user_length);
    memcpy(password_chunk, password, password_length);

    int pipe_fds[2];
    if (pipe(pipe_fds) == -1) {
        perror("pipe");
        return 1;
    }

    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        close(pipe_fds[0]);
        close(pipe_fds[1]);
        return 1;
    }

    if (child_pid == 0) {
        close(pipe_fds[1]);
        if (dup2(pipe_fds[0], STDIN_FILENO) == -1) {
            perror("dup2");
            _exit(1);
        }
        close(pipe_fds[0]);

        execl("./validate", "validate", (char *)NULL);
        perror("execl");
        _exit(1);
    }

    close(pipe_fds[0]);
    int write_error = 0;
    if (write_all(pipe_fds[1], user_chunk, sizeof(user_chunk)) == -1 ||
        write_all(pipe_fds[1], password_chunk, sizeof(password_chunk)) == -1) {
        perror("write");
        write_error = 1;
    }
    close(pipe_fds[1]);

    int status;
    while (waitpid(child_pid, &status, 0) == -1) {
        if (errno != EINTR) {
            perror("waitpid");
            return 1;
        }
    }

    if (write_error) {
        return 1;
    }
    if (!WIFEXITED(status)) {
        return 1;
    }

    switch (WEXITSTATUS(status)) {
    case 0:
        printf("%s", SUCCESS);
        break;
    case 1:
        return 0;
    case 2:
        printf("%s", INVALID);
        break;
    case 3:
        printf("%s", NO_USER);
        break;
    }

    return 0;
}
