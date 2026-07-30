#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>  // socket(), connect(), send(), recv()[cite: 1]
#include <netinet/in.h>  // struct sockaddr_in, AF_INET[cite: 1]
#include <arpa/inet.h>   // htons(), inet_pton()[cite: 1]

#define PORT 8080
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 1024


int main(){ 
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(server_fd == -1){
        perror("failed to open");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);  
    
    
    if(connect(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0){
        perror("Failed to connect");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Connected to server! Type 'quit' to exit.\n\n");

    while (1) {
        printf("Enter expression > ");
        fflush(stdout);

        char input[BUFFER_SIZE];
        if (fgets(input, sizeof(input), stdin) == NULL) break;

        if (strncmp(input, "quit", 4) == 0 || strncmp(input, "exit", 4) == 0) {
            printf("Disconnecting...\n");
            break; 
        }

        write(server_fd, input, strlen(input));

        char response[BUFFER_SIZE];
        memset(response, 0, sizeof(response));
        ssize_t bytes_read = read(server_fd, response, sizeof(response) - 1);

        if (bytes_read > 0) {
            response[bytes_read] = '\0';
    
        if (strncmp(response, "ERROR", 5) == 0) {
            printf("Expression is invalid\n\n");
            continue; 
        }
    
        printf("Result = %s", response);
        } else {
            printf("Server disconnected.\n");
            break;
        }
    }


    close(server_fd);
    return 0;
}
