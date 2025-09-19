#include "pathfinder.h"

void mx_add_bridge(t_graph *graph, char *island1, char *island2, int length) {
    int idx1 = mx_get_island_index(graph, island1);
    int idx2 = mx_get_island_index(graph, island2);

    if (idx1 < 0) {
        idx1 = mx_add_island(graph, island1);
        
        if (idx1 == -1) return;  // early exit if there was an error
    }
    
    if (idx2 < 0) {
        idx2 = mx_add_island(graph, island2);
        
        if (idx2 == -1) return;  // early exit if there was an error
    }

    // ensure indices are valid before accessing the matrix
    if (idx1 >= 0 && idx2 >= 0 && idx1 < graph->island_count && idx2 < graph->island_count) {
        graph->adj_matrix[idx1][idx2] = length;
        graph->adj_matrix[idx2][idx1] = length; // for undirected graphs
    }
}

