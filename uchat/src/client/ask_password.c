#include "uchat.h"
#include <string.h>
#include <stdio.h>


// This function asks a user for a password
char *ask_password(void) {
    printf("Enter your password: ");
    char *password = NULL;
    size_t password_len = 0;
    ssize_t password_read = getline(&password, &password_len, stdin);
    while (password_read <= 4 || password_read - 1 > 30) {
        printf("Your password's length: %zd. Try again: ", password_read - 1);
        password_len = 0;
        password_read = getline(&password, &password_len, stdin);
    }

    if (password[password_read - 1] == '\n')
        password[password_read - 1] = '\0';

    return password;
}
