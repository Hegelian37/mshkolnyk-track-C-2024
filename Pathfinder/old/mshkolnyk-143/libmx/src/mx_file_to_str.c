#include "../../inc/libmx.h"

int mx_open_file(const char *file) {
    if (!file) {
        return -1;
    }

    int fd = open(file, O_RDONLY);
    
    if (fd < 0) {
        return -1;
    }

    return fd;
}

int mx_get_file_size(int fd) {
    // sub-function to get the file size
    char buffer[1024];
    int total_size = 0;
    int bytes_read;

    while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
        total_size += bytes_read;
    }

    if (bytes_read < 0) {
        return -1;
    }

    return total_size;
}

char *mx_read_file(int fd, int file_size) {
    // sub-function to actually read contents
    char *file_content = (char *)malloc(file_size + 1);

    if (!file_content) {
        return NULL;
    }

    int bytes_read = read(fd, file_content, file_size);
    
    if (bytes_read < 0) {
        free(file_content);
        return NULL;
    }

    file_content[bytes_read] = '\0';
    
    return file_content;
}

char *mx_file_to_str(const char *file) {
    // open the file
    int fd = mx_open_file(file);
    
    if (fd < 0) {
        return NULL;
    }

    // calculate the file size
    int file_size = mx_get_file_size(fd);
    
    if (file_size <= 0) {
        close(fd);
        return NULL;
    }
    
    close(fd);
    fd = mx_open_file(file);
    if (fd < 0) {
        return NULL;
    }

    // read the file content
    char *file_content = mx_read_file(fd, file_size);
    
    close(fd);

    return file_content;
}

