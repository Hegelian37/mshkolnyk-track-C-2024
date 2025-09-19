#include "../inc/pathfinder.h"

int mx_mod_strtoi(const char *str) {
    // Handle special case: strings starting with '0' or ' ' and followed by more characters.
    if (str[0] == '0' || str[0] == ' ') {
        if (str[1] != '\0') {
            return -1;
        }
    }

    // Skip leading spaces
    const char *ptr = str;
    
    for (; mx_isspace((unsigned char)*ptr); ptr++);

    // Handle sign
    int sign = (*ptr == '-') ? -1 : 1;
    
    if (*ptr == '+'
        || *ptr == '-') ptr++; // Skip sign if present

    // Parse the number
    unsigned long convert_result = 0;
    unsigned long max_cmp = (unsigned long)INT_MAX;
    int valid = 0;

    for (; *ptr; ptr++) {
        int digit = -1;

        if (*ptr >= '0' 
            && *ptr <= '9') {
            digit = *ptr - '0';
        }
        else if (*ptr >= 'a' 
            && *ptr <= 'z') {
            digit = *ptr - 'a' + 10;
        }
        else if (*ptr >= 'A'
            && *ptr <= 'Z') {
            digit = *ptr - 'A' + 10;
        }
        
        if (digit == -1
            || digit >= 10) break; // stop if invalid digit for base 10

        unsigned long next_convert_result = convert_result * 10 + digit;

        // Check for overflow
        if (next_convert_result < convert_result) {
            convert_result = ULONG_MAX; // Overflow: set convert result to maximum possible value
            break;
        }
        else {
            convert_result = next_convert_result; // Update convert result with the valid next value
            valid = 1; // Mark as valid if we successfully parsed a digit
        }
    }

    // Handle invalid input
    if (!valid 
        || *ptr != '\0') {
        return -1;
    }

    // Check for range and sign
    if (convert_result > max_cmp) {
        return (sign == -1) ? INT_MIN : INT_MAX;
    }

    return (int)(sign * convert_result);
}

