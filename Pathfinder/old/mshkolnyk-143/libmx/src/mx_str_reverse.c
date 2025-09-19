#include "../../inc/libmx.h"

void mx_str_reverse(char *s) {
    int l = 0;
    
    while (s[l] != '\0') {
        l++;
    }
    
    if (l > 0) {
        for (int i = 0; i < l / 2; i++) {
            char temp = s[i];
            s[i] = s[l - 1 - i];
            s[l - 1 - i] = temp;
        }
    }
    else {
        return;
    }
}

