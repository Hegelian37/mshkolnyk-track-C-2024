#include "../../inc/libmx.h"

unsigned int mx_count_substr_occurrences(const char *str, const char *sub) {
    // sub-function of replace_substr - counts occurences
    unsigned int count = 0;
    unsigned int sub_len = mx_strlen(sub);
    const char *tmp = str;

    while ((tmp = mx_strstr(tmp, sub)) != NULL) {
        count++;
        tmp += sub_len;
    }

    return count;
}

void mx_replace_substr_in_string(const char *str, const char *sub, const char *replace, char *new_str) {
    // sub-function of replace_substr - does the job
    const char *current = str;
    unsigned int sub_len = mx_strlen(sub);
    unsigned int replace_len = mx_strlen(replace);
    char *new_current = new_str;

    while (*current) {
        char *pos = mx_strstr(current, sub);
        if (pos) {
            unsigned int len_before = pos - current;
            mx_memcpy(new_current, current, len_before);
            new_current += len_before;
            mx_memcpy(new_current, replace, replace_len);
            new_current += replace_len;
            current = pos + sub_len;
        }
        else {
            mx_memcpy(new_current, current, mx_strlen(current) + 1);
            break;
        }
    }
}

char *mx_replace_substr(const char *str, const char *sub, const char *replace) {
    // main function
    if (!str
        || !sub
        || !replace) {
        return NULL;
    }

    unsigned int count = mx_count_substr_occurrences(str, sub);

    if (count == 0) {
        return mx_strdup(str);
    }

    unsigned int new_len = mx_strlen(str) - count * mx_strlen(sub) + count * mx_strlen(replace);
    char *new_str = (char *)malloc(new_len + 1);

    if (!new_str) {
        return NULL;
    }

    mx_replace_substr_in_string(str, sub, replace, new_str);
    return new_str;
}

