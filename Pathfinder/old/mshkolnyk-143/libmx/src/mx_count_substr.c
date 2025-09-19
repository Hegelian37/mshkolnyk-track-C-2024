#include "../../inc/libmx.h"

int mx_count_substr(const char *str, const char *sub) {
    if (!str
        || !sub) {
        return -1;
    }

    if (*str == '\0'
        || *sub == '\0') {
        return 0;
    }

    int count = 0;
    int i, j;

    for (i = 0; str[i] != '\0'; i++) {
        for (j = 0; sub[j] != '\0'; j++) {
            if (str[i + j] != sub[j]) {
                break;
            }
        }

        if (sub[j] == '\0') {
            count++;
        }
    }

    return count;
}

