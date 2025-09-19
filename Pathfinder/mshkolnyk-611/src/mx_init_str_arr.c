#include "../inc/pathfinder.h"

void mx_init_str_arr(int size, char *arr[size]) {
    int i = 0;
    
    while (i < size) {
        arr[i] = NULL;
        i++;
    }
}

