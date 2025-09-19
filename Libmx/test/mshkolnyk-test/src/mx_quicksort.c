#include "../inc/libmx.h"

int mx_quicksort(char **arr, int left, int right) {
    if (!arr) {
        return -1;  // Return -1 if the array does not exist.
    }

    int swaps = 0;

    if (left < right) {
        // Select the middle element as the pivot
        int pivot_idx = (left + right) / 2;
        char *pivot = arr[pivot_idx];
        int pivot_len = mx_strlen(pivot);

        int i = left;
        int j = right;

        while (i <= j) {
            // Move `i` to the right until an element longer than the pivot is found
            while (mx_strlen(arr[i]) < pivot_len) {
                i++;
            }

            // Move `j` to the left until an element shorter than the pivot is found
            while (mx_strlen(arr[j]) > pivot_len) {
                j--;
            }

            // Swap elements if i is still to the left of j
            if (i <= j) {
                if (i != j) {
                    char *temp = arr[i];
                    arr[i] = arr[j];
                    arr[j] = temp;
                    swaps++;
                }
                i++;
                j--;
            }
        }

        // Recursively sort the left and right partitions
        swaps += mx_quicksort(arr, left, j);
        swaps += mx_quicksort(arr, i, right);
    }

    return swaps;
}

