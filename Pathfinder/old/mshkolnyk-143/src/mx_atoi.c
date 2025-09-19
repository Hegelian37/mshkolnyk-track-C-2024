#include "pathfinder.h"

int mx_atoi(const char *str) {
    int res = 0;
    int sign = 1;
    int i = 0;

    while (mx_isspace(str[i])) {
        i++;
    }

    if (str[i] == '-'
        || str[i] == '+') {
        sign = (str[i] == '-') ? -1 : 1;
        i++;
    }

    if (!mx_isdigit(str[i])) {
        return -1;
    }

    while (mx_isdigit(str[i])) {
        res = res * 10 + (str[i] - '0');
        i++;
    }

    // strict moment - after processing the number, check if there are any invalid characters left
    if (str[i] != '\0' && !mx_isspace(str[i])) {
        return -1;
    }

    return sign * res;
}

