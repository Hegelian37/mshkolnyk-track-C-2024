#include "pathfinder.h"

void mx_parse_process(char *file_content) {
    t_graph *graph = mx_parse_file(file_content);
    
    if (!graph) {
        free(file_content);
        return;  // exit if parsing failed
    }
    else {
        mx_find_all_shortest_paths(graph);
        mx_free_graph(graph);
    }
    
    free(file_content);
}

