#include "uchat.h"

// Global variables for client sockets and synchronization
int client_sockets[MAX_CLIENTS];
int client_count = 0;
pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

// This function delivers a message to ALL clients
void deliver_public_message(const char *message, int sender_socket) {
    pthread_mutex_lock(&clients_mutex); // Lock the mutex
    for (int i = 0; i < client_count; i++) { // Iterate through active clients
        if (client_sockets[i] != sender_socket)  // Avoid sending to the sender
            send(client_sockets[i], message, strlen(message), 0); // Send a message to 'i' client
    }
    pthread_mutex_unlock(&clients_mutex); // Unlock mutex
}

// Function to handle each client's communication
void *client_handler(void *arg) {
    int client_socket = *(int *)arg;
    free(arg);

    // Create and initialise a buffer and name strings
    int buffer_size = 100;
    char *buffer = calloc(buffer_size, 0);
    char *name = NULL;

    // Accept a username from client
    read(client_socket, buffer, buffer_size);
    name = strdup(buffer);

    // Add client socket to the list
    pthread_mutex_lock(&clients_mutex);
    client_sockets[client_count++] = client_socket;
    pthread_mutex_unlock(&clients_mutex);

    // Client communication loop
    while (1) {
        // Read a message from a client
        int read_value = read(client_socket, buffer, buffer_size);
        // Check if the client has disconnected; If true - break from the loop
        if (read_value == 0) break;

        // Resize the buffer if the message is too long
        if (read_value > buffer_size) {
            buffer_size += read_value - buffer_size;
            void *temp = realloc(buffer, buffer_size);
            buffer = temp;
        }

        buffer[read_value] = '\0'; // Null-terminate the message

        // Create the message to deliver (including the username)
        char message[MAX_USERNAME_LENGTH + buffer_size];
        snprintf(message, sizeof(message), "%s: %s\n", name, buffer);

        // Broadcast the message to all clients
        deliver_public_message(message, client_socket);

        // If the buffer grows too large - decrease it's size
        if (buffer_size > 1000) {
            buffer_size = 100;
            void *temp = realloc(buffer, buffer_size);
            buffer = temp;
        }
    }

    // Remove client socket from list
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] == client_socket) {
            client_sockets[i] = client_sockets[--client_count];
            break;
        }
    }
    pthread_mutex_unlock(&clients_mutex);

    free(buffer);
    free(name);
    close(client_socket);
    return NULL;
}

int main(int argc, char *argv[]) {
    // Check if the provided port is valid
    if (argc != 2 || atoi(argv[1]) < 0) {
        fprintf(stderr, "Usage: ./uchat <port>\n");
        exit(1);
    }

    // Create or/and open a database
    create_db();

    // Call a function that turns uchat_server into a daemon
    daemonize_server();

    // Declare server-related variables and an 'address' struct
    int port = atoi(argv[1]);
    int server_fd, *new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Set up the server
    // ------------------------------------------------------------------------------
    // Create the server socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
        exit(1);

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        close(server_fd);
        exit(1);
    }

    // Set up the server address
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    // Bind the server socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        close(server_fd);
        exit(1);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        close(server_fd);
        exit(1);
    }
    // ------------------------------------------------------------------------------

    // Accept new client connections and handle them in separate threads
    while (1) {
        new_socket = malloc(sizeof(int));
        if ((*new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            free(new_socket);
            continue;
        }

        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, client_handler, (void *)new_socket) != 0) {
            free(new_socket);
            close(*new_socket);
        }

        pthread_detach(thread_id);  // Detach the thread to handle client communication
    }
}
