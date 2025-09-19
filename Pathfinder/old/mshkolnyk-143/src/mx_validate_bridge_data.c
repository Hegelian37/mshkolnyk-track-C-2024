#include "pathfinder.h"

bool mx_validate_bridge_data(char **bridge_data) {
    if (!bridge_data[0]
        || !bridge_data[1]) {
        return false;
    }

    if (mx_strlen(bridge_data[0]) == 0
        || mx_strlen(bridge_data[1]) == 0) {
        return false;
    }

    int length = mx_atoi(bridge_data[1]);
    if (length <= 0) {
        return false;
    }

    return true;
}

bool mx_validate_format(const char *line) {
    int hyphen_count = 0;
    int comma_count = 0;

    // count hyphens and commas
    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] == '-') {
            hyphen_count++;
        }
        else if (line[i] == ',') {
            comma_count++;
        }
    }

    return (hyphen_count == 1 && comma_count == 1);
}

