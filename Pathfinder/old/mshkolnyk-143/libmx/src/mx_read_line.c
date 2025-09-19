#include "../../inc/libmx.h"

int mx_realloc_buffer(char **lineptr, size_t *buf_size, unsigned int total_read) {
    // sub-function for reallocating buffer size
    *buf_size *= 2;
    char *new_buffer = (char *)malloc(*buf_size);

    if (!new_buffer) {
        free(*lineptr);
        return -1;
    }

    mx_memcpy(new_buffer, *lineptr, total_read);
    free(*lineptr);
    *lineptr = new_buffer;
    return 0;
}

int mx_read_from_fd(int fd, char **buffer, char delim, size_t *buf_size, unsigned int *total_read) {
    // sub-function for reading from the file descriptor
    char ch;
    int bytes_read;

    while ((bytes_read = read(fd, &ch, 1)) > 0) {
        if (ch == delim) {
            break;
        }

        if (*total_read >= *buf_size - 1) {
            if (mx_realloc_buffer(buffer, buf_size, *total_read) == -1) {
                return -1;
            }
        }

        (*buffer)[*total_read] = ch;
        (*total_read)++;
    }

    return bytes_read;
}

int mx_read_line(char **lineptr, size_t buf_size, char delim, const int fd) {
    // main function
    if (fd < 0
        || !lineptr
        || buf_size == 0) {
        return -2;
    }

    *lineptr = (char *)malloc(buf_size);

    if (!(*lineptr)) {
        return -1;
    }

    unsigned int total_read = 0;
    int bytes_read = mx_read_from_fd(fd, lineptr, delim, &buf_size, &total_read);

    if (bytes_read < 0) {
        free(*lineptr);
        return -1;
    }

    (*lineptr)[total_read] = '\0';
    return total_read;
}

