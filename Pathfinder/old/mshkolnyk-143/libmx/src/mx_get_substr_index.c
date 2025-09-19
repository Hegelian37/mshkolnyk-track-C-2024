#include "../../inc/libmx.h"

int mx_get_substr_index(const char *str, const char *sub) {
    if (!str
        || !sub) {
        return -2;
    }

    int i, j;

    for (i = 0; str[i] != '\0'; i++) {
        for (j = 0; sub[j] != '\0'; j++) {
            if (str[i + j] != sub[j]) {
                break;
            }
        }
        
        if (sub[j] == '\0') {
            return i;
        }
    }

    return -1;
}

