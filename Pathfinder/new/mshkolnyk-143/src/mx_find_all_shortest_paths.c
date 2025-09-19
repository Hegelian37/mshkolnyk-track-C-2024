#include "../inc/pathfinder.h"

// Creates a new s_SetRoute structure with the specified capacity
static inline s_SetRoute mx_create_set_route(int cap) {
    return (s_SetRoute){.count = 0, .capacity = cap, .routes = NULL};
}

// Initializes the routes structure for each island pair
static inline void mx_init_routes(int num_islands, s_SetRoute routes[num_islands][num_islands]) {
    int total_capacity = num_islands * num_islands; // Calculate total capacity for each set

    for (int index = 0; index < num_islands * num_islands; index++) {
        int row = index / num_islands; // Determine the row based on the index
        int col = index % num_islands;  // Determine the column based on the index

        // Initialize each route pair
        routes[row][col] = mx_create_set_route(total_capacity);
    }
}

// Allocates and copies a new route into the set_route
static inline void mx_add_route(s_SetRoute *set_route, const s_Route *route) {
    if (set_route->routes == NULL) {
        void *allocated_routes = malloc(set_route->capacity * sizeof(s_Route));
        
        // Assign if successful, otherwise handle failure gracefully
        if (allocated_routes != NULL) {
            set_route->routes = allocated_routes;
        } else {
            // Handle allocation failure (e.g., log or set a flag)
            return;
        }
    }

    if (set_route->count >= set_route->capacity) return;

    s_Route new_route = {.length = route->length, .distance = route->distance};
    new_route.route = malloc(sizeof(int) * route->length);
    if (!new_route.route) return;

    mx_memcpy(new_route.route, route->route, route->length * sizeof(int));
    set_route->routes[set_route->count++] = new_route;
}

// Clears and replaces routes if a shorter path is found, or appdestinations if distance is equal
static inline void mx_update_routes(s_SetRoute *set_route, s_Route *current_route) {
    int shortest_distance = (set_route->count > 0) ? set_route->routes[0].distance : INT_MAX;

    if (current_route->distance < shortest_distance) {
        // Clear all existing routes since a shorter route is found
        for (int i = 0; i < set_route->count; i++) {
            free(set_route->routes[i].route);
        }
        set_route->count = 0;
    }
    // Add route if distance is the shortest or equal to the current shortest
    if (current_route->distance <= shortest_distance) {
        mx_add_route(set_route, current_route);
    }
}

// Handles updating the current path by adding or removing nodes
static inline void mx_update_path(s_Route *current_route, int node, int change_distance) {
    current_route->route[current_route->length++] = node;
    current_route->distance += change_distance;
}

// Reverses the path update when backtracking
static inline void mx_reverse_update_path(s_Route *current_route, int change_distance) {
    current_route->distance -= change_distance;
    current_route->length--;
}

// Executes a recursive search for paths between islands
static inline void mx_explore_paths(int origin, int destination, int num_islands, int *visited, int distance_matrix[num_islands][num_islands], s_Route *current_route, s_SetRoute route_collection[num_islands][num_islands]) {
    int candidate = 0; // Begin from the first candidate node
    
    // Base case: we’ve reached the destination
    if (origin == destination) {
        mx_update_routes(&route_collection[current_route->route[0]][destination], current_route);
        return;
    }

    visited[origin] = 1; // Mark the origin island as visited

    while (candidate < num_islands) {
        int travel_distance = distance_matrix[origin][candidate];
        
        // Skip if candidate is visited or unreachable
        if (visited[candidate] || travel_distance <= 0) {
            candidate++;
            continue;
        }

        // Extdestination the path with the current candidate
        mx_update_path(current_route, candidate, travel_distance);

        // Recursive call with the candidate as the new origin
        mx_explore_paths(candidate, destination, num_islands, visited, distance_matrix, current_route, route_collection);

        // Reverse path update to backtrack
        mx_reverse_update_path(current_route, travel_distance);
        
        candidate++;
    }

    visited[origin] = 0; // Unmark origin for alternative paths
}

// Finds all shortest paths between unique pairs of islands
void mx_find_all_shortest_paths(int num_islands, int distance_mx[num_islands][num_islands], s_SetRoute routes[num_islands][num_islands]) {
    int visited[num_islands];
    int path[num_islands];

    mx_init_routes(num_islands, routes);

    s_Route current_route = {.route = path, .length = 1, .distance = 0};

    for (int origin = 0; origin < num_islands - 1; origin++) {
        current_route.route[0] = origin;  // Initialize origining point once for this origin island

        for (int destination = origin + 1; destination < num_islands; destination++) {
            mx_memset(visited, 0, sizeof(visited));  // Reset visited array for each (origin, destination) pair
            mx_explore_paths(origin, destination, num_islands, visited, distance_mx, &current_route, routes);
        }
    }
}

