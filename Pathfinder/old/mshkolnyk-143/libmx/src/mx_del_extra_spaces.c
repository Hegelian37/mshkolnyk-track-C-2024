#include "../../inc/libmx.h"

bool mx_is_space(char c) {
    // a sub-function that finds whether a char is a space or not
    return (c == ' ' || c == '\n' || c == '\t' || c == '\v' || c == '\f' || c == '\r');
}

int mx_calc_new_length(const char *trim_str, int *word_cnt) {
    // sub-function of del_extra_spaces that calculates the length of the new string
    int len = 0;
    bool was_space = false;

    for (int i = 0; trim_str[i] != '\0'; i++) {
        if (mx_is_space(trim_str[i]) && !was_space) {
            (*word_cnt)++;
            was_space = true;
        }
        else if (!mx_is_space(trim_str[i])) {
            was_space = false;
            len++;
        }
    }

    return len;
}

void mx_fill_new_string(const char *trim_str, char *new_str) {
    // sub-function of del_extra_spaces that fills the new string
    int cnt = 0;
    bool was_space = false;

    for (int i = 0; trim_str[i] != '\0'; i++) {
        if (mx_is_space(trim_str[i]) && !was_space) {
            new_str[cnt++] = ' ';
            was_space = true;
        }
        else if (!mx_is_space(trim_str[i])) {
            was_space = false;
            new_str[cnt++] = trim_str[i];
        }
    }
}

char *mx_del_extra_spaces(const char *str) {
    // main function
    char *trim_str = mx_strtrim(str);

    if (trim_str == NULL) {
        return NULL;
    }

    int word_cnt = 0;
    int len = mx_calc_new_length(trim_str, &word_cnt);

    char *new_str = mx_strnew(len + word_cnt);
    
    if (new_str == NULL) {
        mx_strdel(&trim_str);
        return NULL;
    }

    mx_fill_new_string(trim_str, new_str);
    mx_strdel(&trim_str);
    return new_str;
}

