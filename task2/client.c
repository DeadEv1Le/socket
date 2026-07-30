#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock_fd;
    struct sockaddr_in serv_addr;

    if ((sock_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("Invalid address / Address not supported");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    if (connect(sock_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection Failed");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    printf("Connected to Auth Server!\n\n");

    char input[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    while (1) {
        printf("Enter password > ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        if (strncmp(input, "quit", 4) == 0 || strncmp(input, "exit", 4) == 0) {
            printf("Disconnecting...\n");
            break;
        }

        if (send(sock_fd, input, strlen(input), 0) < 0) {
            perror("Send failed");
            break;
        }

        ssize_t bytes_read = recv(sock_fd, response, sizeof(response) - 1, 0);

        if (bytes_read > 0) {
            response[bytes_read] = '\0';
            printf("Server response: %s", response);
        } else if (bytes_read == 0) {
            printf("Server closed the connection.\n");
            break;
        } else {
            perror("Recv failed");
            break;
        }
    }

    close(sock_fd);
    return 0;
}