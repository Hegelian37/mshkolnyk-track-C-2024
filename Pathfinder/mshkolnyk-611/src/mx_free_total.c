#include "../inc/pathfinder.h"

// Helper function to free the routes for a specific island pair
static void mx_free_routes(s_SetRoute *route_set) {
    if (route_set->routes) {
        int k = 0;
        while (k < route_set->count) {
            free(route_set->routes[k].route); // Free the individual route
            k++;
        }
        free(route_set->routes); // Free the routes array itself
    }
}

void mx_free_total(char *file_content, int num_islands, s_SetRoute routes[num_islands][num_islands]) {
    if (file_content) {
        free(file_content);
    }

    // Free each route set for the given island pairs
    int i = 0;
    while (i < num_islands) {
        int j = 0;
        while (j < num_islands) {
            mx_free_routes(&routes[i][j]); // Use helper function to free routes
            j++;
        }
        i++;
    }

}

