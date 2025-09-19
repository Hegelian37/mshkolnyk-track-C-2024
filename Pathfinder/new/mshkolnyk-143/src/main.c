#include "../inc/pathfinder.h"

// Function to initialize various variables
static inline void mx_init_variables(int *num_islands, int *lines, size_t *distance_total, int *unique_num_islands, int *bridge_length, int *remaining_bridge_length) {
    *num_islands = 0;
    *lines = 1;
    *distance_total = 0;
    *unique_num_islands = 0;
    *bridge_length = 0;
    *remaining_bridge_length = 0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        mx_error_handling(UsageError, NULL, NULL, 0, 0, NULL);
    }

    int num_islands, lines, bridge_length, remaining_bridge_length;
    size_t distance_total;
    int unique_num_islands;

    mx_init_variables(&num_islands, &lines, &distance_total, &unique_num_islands, &bridge_length, &remaining_bridge_length);

    // Open the file
    int file_descriptor = open(argv[1], O_RDONLY);
    
    if (file_descriptor == -1) {
        mx_error_handling(ExistError, argv[1], NULL, 0, 0, NULL);
    }

    // Read file content into buffer
    char file_buffer[512];
    int read_total = 0;
    int bytes_read;

    while ((bytes_read = read(file_descriptor, file_buffer, sizeof(file_buffer))) > 0) {
        read_total += bytes_read;
    }

    if (bytes_read == -1) {
        close(file_descriptor);
        mx_error_handling(UnknownError, NULL, NULL, 0, 0, NULL);
    }

    if (read_total == 0) {
        close(file_descriptor);
        mx_error_handling(EmptyError, argv[1], NULL, 0, 0, NULL);
    }

    // Allocate memory for file_content
    char *file_content = malloc(read_total + 1);
    
    if (!file_content) {
        close(file_descriptor);
        return -1;
    }

    // Close and reopen the file to reset to the beginning
    close(file_descriptor);
    file_descriptor = open(argv[1], O_RDONLY);

    if (file_descriptor == -1) {
        mx_error_handling(ExistError, argv[1], NULL, 0, 0, NULL);
    }

    // Read the file content fully into file_content
    read(file_descriptor, file_content, read_total);
    file_content[read_total] = '\0';

    // Close the file
    close(file_descriptor);

    // Call the parsing and processing function
    mx_parse_process(&num_islands, file_content, &distance_total, &unique_num_islands);

    return 0;
}

