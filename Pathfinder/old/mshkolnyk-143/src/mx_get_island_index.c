#include "pathfinder.h"

int mx_get_island_index(t_graph *graph, const char *island) {
    for (int i = 0; i < graph->island_count; i++) {
        if (graph->islands[i]
            && mx_strcmp(graph->islands[i], island) == 0) {
            return i;
        }
    }
    return -1;
}

