#include "../inc/pathfinder.h"

void mx_print_routes(int num_islands, s_SetRoute routes[num_islands][num_islands], int distance_mx[num_islands][num_islands], char *island_names[]) {
    int origin = 0;
    
    while (origin < num_islands) {
        int destination = 0;
        
        while (destination < num_islands) {
            if (origin != destination) {
                s_SetRoute *route_set = &routes[origin][destination];
                int i = 0;

                while (i < route_set->count) {
                    s_Route *route = &route_set->routes[i];

                    // Print header and path
                    write(1, "========================================\n", 41);
                    write(1, "Path: ", 6);
                    write(1, island_names[origin], mx_strlen(island_names[origin]));
                    write(1, " -> ", 4);
                    write(1, island_names[destination], mx_strlen(island_names[destination]));
                    write(1, "\n", 1);

                    // Print the route sequence
                    write(1, "Route: ", 7);
                    int j = 0;
                    
                    while (j < route->length) {
                        write(1, island_names[route->route[j]], mx_strlen(island_names[route->route[j]]));
                        
                        if (j < route->length - 1) {
                            write(1, " -> ", 4);
                        }
                        
                        j++;
                    }

                    write(1, "\n", 1);

                    // Print the distance calculation
                    write(1, "Distance: ", 10);
                    int k = 0;
                    
                    if (route->length > 2) {
                        while (k < route->length - 1) {
                            int segment_distance = distance_mx[route->route[k]][route->route[k + 1]];
                            char *distance_str = mx_int_to_str(segment_distance);
                            write(1, distance_str, mx_strlen(distance_str));
                            
                            if (k < route->length - 2) {
                                write(1, " + ", 3);
                            }
                            
                            k++;
                        }
                        
                        write(1, " = ", 3);
                    }
                    
                    char *total_distance_str = mx_int_to_str(route->distance);
                    write(1, total_distance_str, mx_strlen(total_distance_str));
                    write(1, "\n========================================\n", 42);
                    i++;
                }
            }
            
            destination++;
        }
        
        origin++;
    }
}

