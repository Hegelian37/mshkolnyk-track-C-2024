#include "../inc/pathfinder.h"

char *mx_extract_data(char **ptr, char del, int *remaining_length) {
    char *begin = *ptr;
    char *edge = mx_strchr(begin, del);

    if ((edge - begin) >= *remaining_length
        || edge == NULL) {
        return NULL;
    }

    *edge = '\0';
    *ptr = edge + 1;
    *remaining_length = *remaining_length - (edge - begin + 1);

    return begin;
}

