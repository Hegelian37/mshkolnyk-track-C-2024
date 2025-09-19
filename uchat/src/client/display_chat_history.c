#include "uchat.h"

// This function displays the chat's history
void display_chat_history(sqlite3 *uchat_database) {
    // Write a sqlite statement that will display the username, message, and time when it was sent
    const char *sqlite_display_history = "SELECT users.username, messages.message, messages.time "
                                         "FROM users "
                                         "INNER JOIN messages ON users.id = messages.user_id "
                                         "ORDER BY messages.time";
    sqlite3_stmt *stmt_output;

    // Prepare the statement and check for errors
    if (sqlite3_prepare_v2(uchat_database, sqlite_display_history, -1, &stmt_output, 0) != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(uchat_database));
        exit(1);
    }

    printf("Chat history:\n");
    printf("-------------------------------------------------\n");

    // Display the whole chat history
    while (sqlite3_step(stmt_output) == SQLITE_ROW) {
        const unsigned char *username = sqlite3_column_text(stmt_output, 0);
        const unsigned char *message_output = sqlite3_column_text(stmt_output, 1);
        const unsigned char *time = sqlite3_column_text(stmt_output, 2);
        printf("[%s] %s: %s\n", time, username, message_output);
    }

    printf("-------------------------------------------------\nNew messages ('q' to exit):\n");

    // Free the resources
    sqlite3_finalize(stmt_output);
}
