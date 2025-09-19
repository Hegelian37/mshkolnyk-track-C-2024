#include "uchat.h"

int main(int argc, char *argv[]) {
    // Check if provided IP and port are valid
    if (argc != 3 || atoi(argv[1]) < 0) {
        fprintf(stderr, "Usage: ./uchat <port>\n");
        exit(1);
    }

    // Declare port and socket variables, as well as struct to store server address
    int port = atoi(argv[2]);
    int sock;
    struct sockaddr_in serv_addr;

    // Set up the client
    // ------------------------------------------------------------------------------
    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        fprintf(stderr, "Socket creation error\n");
        exit(1);
    }

    // Set up the server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);

    // Convert IP address from text to binary form
    if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid address or address not supported\n");
        close(sock);
        exit(1);
    }

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        fprintf(stderr, "The server is unavailable at the moment.");
        close(sock);
        exit(1);
    }
    // ------------------------------------------------------------------------------

    printf("Connection established!\n");

    // Ask the user for username and password
    char *name = ask_username();
    char *password = ask_password();

    // Open a database
    sqlite3 *uchat_database;
    int rc = sqlite3_open("uchat_database.db", &uchat_database);

    // Check for errors
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(uchat_database));
        sqlite3_close(uchat_database);
        exit(1);
    }

    // Save user's data in the database
    insert_user_data(uchat_database, name, password);
    free(password);

    // Send the username to the server
    send(sock, name, strlen(name), 0);

    // Create a separate thread to receive messages from the server
    pthread_t receive_thread;
    if (pthread_create(&receive_thread, NULL, receive_messages, (void *)&sock) != 0) {
        fprintf(stderr, "pthread_create failed");
        close(sock);
        free(name);
        exit(1);
    }

    // Display the chat history
    display_chat_history(uchat_database);

    // Send messages to the server
    while (1) {
        // Ask the user for a message
        char *message = NULL;
        size_t len = 0;
        ssize_t message_read = getline(&message, &len, stdin);

        // Null-terminate the string
        if (message_read > 0 && message[message_read - 1] == '\n')
            message[message_read - 1] = '\0';

        // Check if the user wants to exit the chat
        if (strcmp(message, "q") == 0) {
            free(message);
            break;
        }

        // Call a function that will save any sent message to the database
        save_message(uchat_database, name, message);

        // Send the message to the server
        if (send(sock, message, strlen(message), 0) < 0) {
            fprintf(stderr, "Send failed");
            close(sock);
            free(name);
            free(message);
            sqlite3_close(uchat_database);
            exit(1);
        }

        free(message);
    }

    // Cleanup
    free(name);
    close(sock);
    sqlite3_close(uchat_database);
    return 0;
}
