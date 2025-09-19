#include "pathfinder.h"

t_graph *mx_create_graph(int island_count) {
    t_graph *graph = malloc(sizeof(t_graph));
    if (!graph) return NULL;

    graph->max_island_count = island_count;  // set maximum capacity from first line
    graph->island_count = 0;

    // allocate memory for the adjacency matrix
    graph->adj_matrix = malloc(sizeof(int *) * island_count);
    for (int i = 0; i < island_count; i++) {
        graph->adj_matrix[i] = malloc(sizeof(int) * island_count);
        
        for (int j = 0; j < island_count; j++) {
            graph->adj_matrix[i][j] = INT_MAX; // initialize to a large number
        }
    }

    // allocate memory for the islands
    graph->islands = malloc(sizeof(char *) * island_count);
    
    for (int i = 0; i < island_count; i++) {
        graph->islands[i] = NULL; // initialize to NULL
    }

    return graph;
}

