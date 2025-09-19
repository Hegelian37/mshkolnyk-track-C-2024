#include "uchat.h"

// This functions asks a user for their username
char *ask_username(void) {
    printf("Enter your username (maximum 30 characters): ");
    char *name = NULL;
    size_t name_len = 0;
    ssize_t name_read = getline(&name, &name_len, stdin);
    while (strlen(name) > 30 || strlen(name) <= 4) {
        printf("Your username's length: %lu. Try again.\n", strlen(name) - 1);
        printf("Enter your username (maximum 30 characters): ");
        name_len = 0;
        name_read = getline(&name, &name_len, stdin);
    }

    // Null-terminate the string
    if (name_read > 0 && name[name_read - 1] == '\n')
        name[name_read - 1] = '\0';

    return name;
}
