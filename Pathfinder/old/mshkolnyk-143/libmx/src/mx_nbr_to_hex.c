#include "../../inc/libmx.h"

static int mx_hex_length(unsigned long nbr) {
    // sub-function to find the length of the number
    int length = 0;
    
    while (nbr > 0) {
        length++;
        nbr /= 16;
    }

    return (length == 0) ? 1 : length;
}

char *mx_nbr_to_hex(unsigned long nbr) {
    // main function
    if (nbr == 0) {
        char *result = (char *)malloc(2);
        result[0] = '0';
        result[1] = '\0';
        return result;
    }

    int len = mx_hex_length(nbr);
    char *hex = (char *)malloc(len + 1);

    if (!hex) {
        return NULL;
    }

    hex[len] = '\0';

    for (int i = len - 1; i >= 0; i--) {
        unsigned long remainder = nbr % 16;

        if (remainder < 10) {
            hex[i] = remainder + '0';
        }
        else {
            hex[i] = remainder - 10 + 'a';
        }

        nbr /= 16;
    }

    return hex;
}

