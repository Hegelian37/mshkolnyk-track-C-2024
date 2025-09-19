#include "../../inc/libmx.h"

int mx_get_digit_count(int num) {
    // sub-function for counting digits in int
    int count = (num == 0) ? 1 : 0;
    
    while (num != 0) {
        num /= 10;
        count++;
    }

    return count;
}

char *mx_itoa(int number) {
    // main function
    int is_negative = (number < 0) ? 1 : 0;
    int len = mx_get_digit_count(number) + is_negative;
    unsigned int n = (is_negative) ? -number : number;
    char *str = (char *)malloc((len + 1) * 1);
    
    if (!str) {
        return NULL;
    }
    
    str[len] = '\0';

    for (int i = len - 1; i >= is_negative; i--) {
        str[i] = (n % 10) + '0';
        n /= 10;
    }

    if (is_negative) {
        str[0] = '-';
    }
    
    return str;
}

