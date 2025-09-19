#include "../inc/pathfinder.h"

int mx_find_island_name(int size, char *islands[size], char *island_name, int *unique_num_islands) {
    int i = 0;
    
    while (i < size) {
        int island_found = islands[i] && mx_strcmp(islands[i], island_name) == 0;
        
        if (island_found) {
            return i;
        }
        
        i++;
    }

    i = 0;
    
    while (i < size) {
        int empty_spot = islands[i] == NULL;
        
        if (empty_spot) {
            islands[i] = island_name;
            (*unique_num_islands)++;
            return i;
        }
        
        i++;
    }

    return -1;
}

