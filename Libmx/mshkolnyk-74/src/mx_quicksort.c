#include "../inc/libmx.h"

void mx_swap_str(char **s1, char **s2) {
    // sub-function for swapping pointers
    char *temp = *s1;
    *s1 = *s2;
    *s2 = temp;
}

int mx_swap_if_needed(char **arr, int i, int j) {
    // a quicksort sub-function that swaps array points if needed
    if (i != j) {
        mx_swap_str(&arr[i], &arr[j]);
        return 1;
    }

    return 0;
}

int mx_partition(char **arr, int left, int right, int *i, int *j) {
    // another quicksort sub-function that separates parts of array
    *i = left;
    *j = right;
    char *pivot = arr[(left + right) / 2];

    while (*i <= *j) {
        while (mx_strlen(arr[*i]) < mx_strlen(pivot)) {
            (*i)++;
        }

        while (mx_strlen(arr[*j]) > mx_strlen(pivot)) {
            (*j)--;
        }

        if (*i <= *j) {
            return 1; 
        }
    }

    return 0;
}

int mx_quicksort(char **arr, int left, int right) {
    // main function
    if (!arr) {
        return -1;
    }

    int swaps = 0;

    if (left < right) {
        int i, j;

        if (mx_partition(arr, left, right, &i, &j)) {
            swaps += mx_swap_if_needed(arr, i, j);
            i++;
            j--;
        }

        swaps += mx_quicksort(arr, left, j);
        swaps += mx_quicksort(arr, i, right);
    }

    return swaps;
}

