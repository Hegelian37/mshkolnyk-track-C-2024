#include "pathfinder.h"

void mx_free_graph(t_graph *graph) {
    for (int i = 0; i < graph->island_count; i++) {
        free(graph->adj_matrix[i]);
    }
    
    free(graph->adj_matrix);

    for (int i = 0; i < graph->island_count; i++) {
        free(graph->islands[i]);
    }
    
    free(graph->islands);

    free(graph);
}

