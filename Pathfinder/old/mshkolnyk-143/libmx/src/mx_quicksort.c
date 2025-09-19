#include "../../inc/libmx.h"

static void mx_swap_str(char **s1, char **s2) {
    // sub-function for swapping pointers
    char *temp = *s1;
    *s1 = *s2;
    *s2 = temp;
}

static int mx_partition(char **arr, int left, int right, char *pivot, int *count_swaps) {
    // sub-function for quicksort partition
    int i = left, j = right;

    while (i <= j) {
        while (mx_strlen(arr[i]) < mx_strlen(pivot) || 
              (mx_strlen(arr[i]) == mx_strlen(pivot) && mx_strcmp(arr[i], pivot) < 0)) {
            i++;
        }
        
        while (mx_strlen(arr[j]) > mx_strlen(pivot) || 
              (mx_strlen(arr[j]) == mx_strlen(pivot) && mx_strcmp(arr[j], pivot) > 0)) {
            j--;
        }
        
        if (i <= j) {
            mx_swap_str(&arr[i], &arr[j]);
            if (i != j) {
                (*count_swaps)++;
            }
            
            i++;
            j--;
        }
    }
    return i;  // return the index for recursive partitioning
}

int mx_quicksort(char **arr, int left, int right) {
    if (!arr) {
        return -1;
    }

    if (left >= right) {
        return 0;
    }

    char *pivot = arr[left + (right - left) / 2];
    int count_swaps = 0;

    int partition_index = mx_partition(arr, left, right, pivot, &count_swaps);

    count_swaps += mx_quicksort(arr, left, partition_index - 1);
    count_swaps += mx_quicksort(arr, partition_index, right);

    return count_swaps;
}

