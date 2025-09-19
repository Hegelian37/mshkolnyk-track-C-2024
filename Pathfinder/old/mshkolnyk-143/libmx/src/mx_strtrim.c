#include "../../inc/libmx.h"

bool mx_is_space_diff(char c) {
    // sub-function; name different from mx_is_space in mx_del_extra_spaces -- just in case
    return (c == ' ' || c == '\n' || c == '\t' || c == '\v' || c == '\f' || c == '\r');
}

char *mx_strtrim(const char *str) {
    // main function
    if (str == NULL) {
        return NULL;
    }

    int strLen = mx_strlen(str);
    int new_strLen = strLen;
    int leadingSpaces = 0;
    
    for (int i = 0; i < strLen && mx_is_space_diff(str[i]); i++) {
        leadingSpaces++;
    }

    int trailingSpaces = 0;

    for (int i = strLen - 1; i >= 0 && mx_is_space_diff(str[i]); i--) {
        trailingSpaces++;
    }

    new_strLen -= (leadingSpaces + trailingSpaces);
    char *new_str = mx_strnew(new_strLen);

    if (new_str == NULL) {
        return NULL;
    }

    new_str = mx_strncpy(new_str, str + leadingSpaces, new_strLen);
    return new_str;
}

