#include "../inc/pathfinder.h"

static inline void mx_parse_file(int *num_islands, char *file_content, size_t *distance_total, int *unique_num_islands, int distance_mx[][MAX_NUM_ISLANDS], char **islands, s_SetRoute routes[][MAX_NUM_ISLANDS]) {
    int line = 1;
    char *ptr = file_content;
    int remaining_bridge_length = mx_strlen(file_content);

    // Extract and validate island count
    char *num_islands_str = mx_extract_data(&ptr, '\n', &remaining_bridge_length);
    
    if (!num_islands_str) {
        mx_error_handling(NumberError, NULL, file_content, line, 0, NULL);
    }

    *num_islands = mx_mod_strtoi(num_islands_str);
    
    if (*num_islands <= 0
        || mx_strchr(num_islands_str, 'f') 
        || *num_islands_str == '\0') {
        mx_error_handling(LineError, NULL, file_content, line, 0, NULL);
    }

    // Initialize arrays based on validated island count
    mx_init_str_arr(*num_islands, islands);
    mx_init_mx(*num_islands, distance_mx);

    // Parsing loop for each line
    while (++line) {
        // Extract islands and validate their names
        char *island1 = mx_extract_data(&ptr, '-', &remaining_bridge_length);
        char *island2 = mx_extract_data(&ptr, ',', &remaining_bridge_length);
        
        if (!mx_island_name_validation(island1) || !mx_island_name_validation(island2)) {
            mx_error_handling(LineError, NULL, file_content, line, *num_islands, NULL);
        }
    
        // Check for duplicate islands
        if (mx_strcmp(island1, island2) == 0) {
            mx_error_handling(LineError, NULL, file_content, line, *num_islands, NULL);
        }
    
        // Extract bridge length
        char *bridge_length_str = mx_extract_data(&ptr, '\n', &remaining_bridge_length);
        
        if (bridge_length_str == NULL) {
            remaining_bridge_length = 0;
            bridge_length_str = ptr;
        }
    
        // Find indices for the islands
        int island1_idx = mx_find_island_name(*num_islands, islands, island1, unique_num_islands);
        int island2_idx = mx_find_island_name(*num_islands, islands, island2, unique_num_islands);
    
        // Validate indices
        if (island1_idx == -1 
            || island2_idx == -1) {
            mx_error_handling(NumberError, NULL, file_content, line, *num_islands, NULL);
        }
    
        // Add bridge and handle possible errors
        short bridge_status = mx_add_bridge(*num_islands, island1_idx, island2_idx, distance_mx, bridge_length_str, distance_total);
        
        if (bridge_status < 0) {
            switch (bridge_status) {
                case -1:
                    mx_error_handling(LineError, NULL, file_content, line, *num_islands, NULL);
                    break;
                case -2:
                    mx_error_handling(DuplicateError, NULL, file_content, line, *num_islands, NULL);
                    break;
                case -3:
                    mx_error_handling(LengthsError, NULL, file_content, line, *num_islands, NULL);
                    break;
                default:
                    break;
            }
        }
    
        // If the bridge length is non-positive, break the loop
        if (remaining_bridge_length <= 0) break;
    }

    if (*unique_num_islands != *num_islands) {
        mx_error_handling(NumberError, NULL, file_content, 0, *num_islands, NULL);
    }

    // After parsing the islands and bridges, find the shortest paths
    mx_find_all_shortest_paths(*num_islands, distance_mx, routes);
    mx_print_routes(*num_islands, routes, distance_mx, islands);
    mx_free_total(file_content, *num_islands, routes);
}

// Main parsing process function
void mx_parse_process(int *num_islands, char *file_content, size_t *distance_total, int *unique_num_islands) {
    // Declare arrays for islands, distance matrix, and routes
    int distance_mx[MAX_NUM_ISLANDS][MAX_NUM_ISLANDS];
    char *islands[MAX_NUM_ISLANDS];
    s_SetRoute routes[MAX_NUM_ISLANDS][MAX_NUM_ISLANDS];

    // Call mx_parse_file to handle initialization, parsing, and processing
    mx_parse_file(num_islands, file_content, distance_total, unique_num_islands, distance_mx, islands, routes);
}

