#include "pathfinder.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        mx_printerr("usage: ./pathfinder [filename]\n");
        return 1;  // exit immediately on usage error
    }
    
    int file_descriptor = open(argv[1], O_RDONLY);
    if (file_descriptor < 0) {
        mx_printerr("error: file ");
        mx_printerr(argv[1]);
        mx_printerr(" does not exist\n");
        return 1;
    }

    // check if the file is empty
    char instbuffer[1];
    ssize_t bytes_read = read(file_descriptor, instbuffer, sizeof(instbuffer));
    if (bytes_read == 0) {
        close(file_descriptor);  // close the file if it is empty
        mx_printerr("error: file ");
        mx_printerr(argv[1]);
        mx_printerr(" is empty\n");
        return 1;
    }

    char *file_content = mx_file_to_str(argv[1]);
    
    mx_parse_process(file_content);

    return 0;
}

