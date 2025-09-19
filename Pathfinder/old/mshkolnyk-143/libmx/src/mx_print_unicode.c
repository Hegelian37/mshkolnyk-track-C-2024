#include "../../inc/libmx.h"

int mx_unicode_to_utf8(wchar_t c, char *utf8) {
    // the sub-function that does all the crucial job of deciding what's what
    if (c < 0
        || c > 0x10FFFF) {
        return 0;
    }
    
    if (c < 0x80) {
        utf8[0] = c;
        return 1;
    }
    else if (c < 0x800) {
        utf8[0] = (c >> 6) | 0xC0;
        utf8[1] = (c & 0x3F) | 0x80;
        return 2;
    }
    else if (c < 0x10000) {
        utf8[0] = (c >> 12) | 0xE0;
        utf8[1] = ((c >> 6) & 0x3F) | 0x80;
        utf8[2] = (c & 0x3F) | 0x80;
        return 3;
    }
    else if (c < 0x110000) {
        utf8[0] = (c >> 18) | 0xF0;
        utf8[1] = ((c >> 12) & 0x3F) | 0x80;
        utf8[2] = ((c >> 6) & 0x3F) | 0x80;
        utf8[3] = (c & 0x3F) | 0x80;
        return 4;
    }

    return 0;
}

void mx_print_unicode(wchar_t c) {
    // main function
    char utf8[4];
    int len = mx_unicode_to_utf8(c, utf8);

    write(1, utf8, len);
}

