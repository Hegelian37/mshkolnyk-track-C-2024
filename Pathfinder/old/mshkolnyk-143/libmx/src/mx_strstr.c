#include "../../inc/libmx.h"

char *mx_strstr(const char *haystack, const char *needle) {
    unsigned int needle_len = mx_strlen(needle);

    if (needle_len == 0) {
        return (char *)haystack;
    }
    
    for (unsigned int i = 0; haystack[i] != '\0'; i++) {
        unsigned int j;
        
        for (j = 0; needle[j] != '\0'; j++) {
            if (haystack[i + j] != needle[j]) {
                break;
            }
        }

        if (needle[j] == '\0') {
            return (char *)(haystack + i);
        }
    }

    return NULL;
}

