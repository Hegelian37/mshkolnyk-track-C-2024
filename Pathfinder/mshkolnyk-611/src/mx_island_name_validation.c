#include "../inc/pathfinder.h"

bool mx_island_name_validation(const char *island_name) {
    if (!island_name
        || *island_name == '\0') {
        return false;
    }
    
    const char *p = island_name;
    
    while (*p) {
        if (!mx_isalpha(*p)) {
            return false;
        }
        
        p++;
    }
    
    return true;
}

