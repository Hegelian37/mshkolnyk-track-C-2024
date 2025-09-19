#include "pathfinder.h"

int mx_add_island(t_graph *graph, const char *island) {
    // find a free spot in the islands array
    for (int i = 0; i < graph->max_island_count; i++) {
        if (!graph->islands[i]) {
            graph->islands[i] = mx_strdup(island);
            graph->island_count++; // increment the count only after successfully adding the island
            return i; // return the index of the newly added island
        }
    }
    
    return -1; // no space to add new island
}

