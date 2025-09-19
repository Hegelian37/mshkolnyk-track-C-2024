#include "uchat.h"

// This function will save the sent message into the database
void save_message(sqlite3 *uchat_database, const char *username, const char *message) {
    sqlite3_stmt *stmt;
    int user_id;

    // Write a statement that finds the user_id associated with the username
    const char *sql_find_user_id = "SELECT id FROM users WHERE username = ?";

    // Prepare the statement and check for errors
    if (sqlite3_prepare_v2(uchat_database, sql_find_user_id, -1, &stmt, 0) != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement to find user_id: %s\n", sqlite3_errmsg(uchat_database));
        exit(1);
    }

    // Bind the sqlite statement with the username
    sqlite3_bind_text(stmt, 1, username, -1, SQLITE_STATIC);

    // Check for errors
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        user_id = sqlite3_column_int(stmt, 0); // Get the user_id
    } else {
        fprintf(stderr, "Username not found: %s\n", username);
        sqlite3_finalize(stmt); // Free the resources
        return;
    }
    sqlite3_finalize(stmt); // Free the resources

    // Insert the message with the found user_id
    const char *sql_insert_message = "INSERT INTO messages (user_id, message) VALUES (?, ?)";

    // Check for errors
    if (sqlite3_prepare_v2(uchat_database, sql_insert_message, -1, &stmt, 0) != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement to insert message: %s\n", sqlite3_errmsg(uchat_database));
        exit(1);
    }

    // Bind the user_id and message to the statement
    sqlite3_bind_int(stmt, 1, user_id);
    sqlite3_bind_text(stmt, 2, message, -1, SQLITE_STATIC);

    // Execute the statement and check for errors
    if (sqlite3_step(stmt) != SQLITE_DONE)
        fprintf(stderr, "Failed to insert message: %s\n", sqlite3_errmsg(uchat_database));

    // Finalize to free resources
    sqlite3_finalize(stmt);
}
