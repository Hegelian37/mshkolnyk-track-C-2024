#include "../inc/libmx.h"

char *mx_int_to_str(int num) {
    int temp = num;
    int l = 0;

    if (num == 0) {
        return mx_strdup("0");
    }
    
    while (temp != 0) {
        l++;
        temp /= 10;
    }

    char *str = (char *)malloc(l + 1);
    
    if (!str) {
        return NULL;
    }

    str[l] = '\0';
    
    while (num != 0) {
        str[--l] = (num % 10) + '0';
        num /= 10;
    }

    return str;
}

