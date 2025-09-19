#include "pathfinder.h"

void mx_find_all_shortest_paths(t_graph *graph) {
    int **dist = mx_copy_matrix(graph->adj_matrix, graph->island_count);
    int **next = malloc(sizeof(int *) * graph->island_count);
    
    for (int i = 0; i < graph->island_count; i++) {
        next[i] = malloc(sizeof(int) * graph->island_count);
        for (int j = 0; j < graph->island_count; j++) {
            if (i != j && graph->adj_matrix[i][j] != INT_MAX) {
                next[i][j] = j;
            }
            else {
                next[i][j] = -1;
            }
        }
    }

    for (int k = 0; k < graph->island_count; k++) {
        for (int i = 0; i < graph->island_count; i++) {
            for (int j = 0; j < graph->island_count; j++) {
                if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX && dist[i][j] > dist[i][k] + dist[k][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k];
                }
            }
        }
    }

    for (int i = 0; i < graph->island_count; i++) {
        for (int j = i + 1; j < graph->island_count; j++) {
            if (dist[i][j] != INT_MAX) {
                mx_printstr("========================================\n");
                mx_printstr("Path: ");
                mx_printstr(graph->islands[i]);
                mx_printstr(" -> ");
                mx_printstr(graph->islands[j]);
                mx_printstr("\n");
                mx_printstr("Route: ");
                mx_print_route(graph, next, i, j);
                mx_printstr("\nDistance: ");
                mx_print_distance(next, dist, i, j);
                mx_printstr("\n========================================\n");
            }
        }
    }

    for (int i = 0; i < graph->island_count; i++) {
        free(dist[i]);
        free(next[i]);
    }
    
    free(dist);
    free(next);
}

