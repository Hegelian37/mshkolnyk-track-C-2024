#include "../inc/pathfinder.h"

void mx_init_mx(int size, int mx[size][size]) {
    int i = 0;
    
    while (i < size) {
        int j = 0;
        
        while (j < size) {
            mx[i][j] = 0;
            j++;
        }
        
        i++;
    }
}

