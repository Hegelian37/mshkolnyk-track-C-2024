#include "uchat.h"

// This function saves a username and a password provided by a user
void insert_user_data(sqlite3 *uchat_database, const char *name, const char *password) {
    // Prepare the command
    const char *sql_insert = "INSERT INTO users (username, password) VALUES (?, ?);";
    sqlite3_stmt *stmt;

    // Prepare the SQL statement for inserting the username and password
    int rc = sqlite3_prepare_v2(uchat_database, sql_insert, -1, &stmt, 0);

    // Check for errors
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(uchat_database));
        sqlite3_close(uchat_database);
        exit(1);
    }

    // Bind the username and password to the statement
    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, password, -1, SQLITE_STATIC);

    // Execute the statement
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Execution failed: %s\n", sqlite3_errmsg(uchat_database));
    }

    // Deallocate resources
    sqlite3_finalize(stmt);
}
