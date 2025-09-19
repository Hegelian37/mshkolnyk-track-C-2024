#include "uchat.h"
#include "libmx.h"

// A function that uses a separate thread in order to receive messages in parallel
void *receive_messages(void *arg) {
    // Allocate 100 bytes for the buffer
    int sock = *(int *)arg;
    int buffer_size = 100;
    char *buffer = calloc(buffer_size, 0);

    // Continuously read messages from the server
    while (1) {
        // Read a message sent by a different client from a server
        int read_value = read(sock, buffer, sizeof(buffer) - 1);
        // Resize the buffer if the message is too long
        if (read_value > buffer_size) {
            buffer_size += read_value - buffer_size;
            void *temp = realloc(buffer, buffer_size);
            buffer = temp;
            free(temp);
        }
        if (read_value <= 0) break; // Check if the client has disconnected; If true - break from the loop

        buffer[read_value] = '\0';  // Null-terminate the message
        printf("%s", buffer);  // Print the received message
    }

    free(buffer);
    return NULL;
}
