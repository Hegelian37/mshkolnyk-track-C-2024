#include "pathfinder.h"

// we create a bridge "key" to compare for duplication check, local
char *mx_create_bridge_key(const char *island1, const char *island2) {
    if (mx_strcmp(island1, island2) < 0) {
        return mx_strjoin(island1, island2);
    }
    else {
        return mx_strjoin(island2, island1);
    }
}

// check for uniqueness of an island, local
bool mx_is_island_unique(char **unique_islands, int unique_island_count, const char *island) {
    for (int i = 0; i < unique_island_count; i++) {
        if (mx_strcmp(unique_islands[i], island) == 0) {
            return false; // duplicate
        }
    }
    
    return true; // unique
}

t_graph *mx_parse_file(const char *file_content) {
    char **lines = mx_strsplit(file_content, '\n');
    int island_count_from_file = mx_atoi(lines[0]);

    if (island_count_from_file <= 0) {
        mx_printerr("error: line 1 is not valid\n");
        mx_del_strarr(&lines);
        return NULL;
    }

    t_graph *graph = mx_create_graph(island_count_from_file);
    
    if (!graph) {
        mx_del_strarr(&lines);
        return NULL;
    }

    // array to store unique islands
    int unique_island_count = 0;
    char **unique_islands = malloc(sizeof(char *) * island_count_from_file * 2);
    
    // variables for duplicate bridges and total bridge length
    char **bridge_checklist = malloc(sizeof(char *) * island_count_from_file * island_count_from_file);
    int bridge_check_count = 0;
    long long total_bridge_length = 0;

    for (int i = 1; lines[i] != NULL; i++) {
        char *line = lines[i];

        // validate the format of the line
        if (!mx_validate_format(line)) {
            mx_print_error(i + 1);
            mx_del_strarr(&lines);
            return NULL;
        }

        char **bridge_data = mx_strsplit(line, '-');
        char **length_data = mx_strsplit(bridge_data[1], ',');

        // validate the length data
        if (length_data == NULL || length_data[0] == NULL || length_data[1] == NULL) {
            mx_print_error(i + 1);
            mx_del_strarr(&lines);
            mx_del_strarr(&bridge_data);
            return NULL;
        }

        // trim whitespace from the islands
        bridge_data[0] = mx_strtrim(bridge_data[0]);
        bridge_data[1] = mx_strtrim(length_data[0]);

        // check for self-loop
        if (mx_strcmp(bridge_data[0], length_data[0]) == 0) {
            mx_print_error(i + 1);
            mx_del_strarr(&lines);
            mx_del_strarr(&length_data);
            mx_del_strarr(&bridge_data);
            return NULL;
        }

        int length = mx_atoi(length_data[1]);

        // check for duplicate bridges
        char *bridge_key = mx_create_bridge_key(bridge_data[0], length_data[0]);
        bool is_duplicate = false;

        for (int j = 0; j < bridge_check_count; j++) {
            if (mx_strcmp(bridge_checklist[j], bridge_key) == 0) {
                is_duplicate = true;
                break;
            }
        }

        if (is_duplicate) {
            mx_printerr("error: duplicate bridges\n");
            mx_del_strarr(&lines);
            mx_del_strarr(&length_data);
            mx_del_strarr(&bridge_data);
            return NULL;
        }

        // store the bridge key to check for duplicates later
        bridge_checklist[bridge_check_count++] = bridge_key;

        // update the total bridge length
        total_bridge_length += length;

        // check if the total length exceeds INT_MAX
        if (total_bridge_length > INT_MAX) {
            mx_printerr("error: sum of bridges lengths is too big\n");
            mx_del_strarr(&lines);
            mx_free_graph(graph);
            return NULL;
        }

        // add the bridge to the graph
        mx_add_bridge(graph, bridge_data[0], length_data[0], length);

        // check for unique islands and add them to the unique list
        if (mx_is_island_unique(unique_islands, unique_island_count, bridge_data[0])) {
            unique_islands[unique_island_count++] = mx_strdup(bridge_data[0]);
        }
        
        if (mx_is_island_unique(unique_islands, unique_island_count, length_data[0])) {
            unique_islands[unique_island_count++] = mx_strdup(length_data[0]);
        }

        // free memory for current line processing
        mx_del_strarr(&length_data);
        mx_del_strarr(&bridge_data);
    }

    if (unique_island_count != island_count_from_file) {
        mx_printerr("error: invalid number of islands\n");
        mx_del_strarr(&lines);
        mx_free_graph(graph);
        return NULL;
    }
    else {
        mx_del_strarr(&lines);
        return graph;
    }
}

