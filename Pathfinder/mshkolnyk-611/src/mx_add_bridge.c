#include "../inc/pathfinder.h"

short mx_add_bridge(int num_islands, int island1_idx, int island2_idx, int distance_mx[num_islands][num_islands], char *bridge_length_str, size_t *distance_total) {
    int distance = mx_mod_strtoi(bridge_length_str);
    
    if (distance <= 0  
        || distance_mx[island1_idx][island2_idx] != 0) {
        return (distance <= 0) ? -1 : -2;  // Return appropriate error
    }

    distance_mx[island1_idx][island2_idx] = distance;
    distance_mx[island2_idx][island1_idx] = distance;
    *distance_total += distance;

    return (*distance_total > INT_MAX) ? -3 : 0;
}

