#include "pathfinder.h"

int **mx_copy_matrix(int **matrix, int size) {
    int **copy = malloc(sizeof(int *) * size);
    
    for (int i = 0; i < size; i++) {
        copy[i] = malloc(sizeof(int) * size);
        
        for (int j = 0; j < size; j++) {
            copy[i][j] = matrix[i][j];
        }
    }
    
    return copy;
}

