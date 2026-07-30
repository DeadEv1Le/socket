#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>  // socket(), bind(), listen(), accept(), send(), recv()[cite: 1]
#include <netinet/in.h>  // struct sockaddr_in, AF_INET, INADDR_ANY[cite: 1]
#include <arpa/inet.h>   // htons(), htonl()[cite: 1]

#define PORT 8080
#define BUFFER_SIZE 1024


int add(int a, int b, int *res) { *res = a + b; return 0; }
int sub(int a, int b, int *res) { *res = a - b; return 0; }
int mul(int a, int b, int *res) { *res = a * b; return 0; }
int divide(int a, int b, int *res) {
    if (b == 0) return -1; // Error!
    *res = a / b;
    return 0; // OK
}

int mod(int a, int b, int *res) {
    if (b == 0) return -1; // Error!
    *res = a % b;
    return 0; // OK
}

struct Operation {
    char op;
    int (*func)(int a, int b, int *res); // Pointer-ով signature
};

struct Operation ops[] = {
    {'+', add}, {'-', sub}, {'*', mul}, {'/', divide}, {'%', mod}
};

#define NUM_OPS (sizeof(ops) / sizeof(ops[0]))


void handle_client(int client_fd) {
     printf("Client accepted \n");
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    while ((bytes_read = read(client_fd, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0';

        int a, b;
        char op_char;
        int error = 1;
        int result = 0;

        if (sscanf(buffer, "%d %c %d", &a, &op_char, &b) == 3) {
            for (unsigned int i = 0; i < NUM_OPS; i++) {
                if (ops[i].op == op_char) {
                    if (ops[i].func(a, b, &result) == 0) {
                        error = 0;
                    }
                    break;
                }
            }
        }

        char response[BUFFER_SIZE];
        if (error) {
            snprintf(response, sizeof(response), "ERROR\n");
        } else {
            snprintf(response, sizeof(response), "%d\n", result);
        }

        write(client_fd, response, strlen(response));
    }

    
    printf("Client disconnected.\n");
    close(client_fd);
}

int main(){ 

    // Create a server socket file
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(server_fd == -1){
        perror("Failed to open a socket ");
        exit(EXIT_FAILURE);
    }
    
    // 2. Enable SO_REUSEADDR
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    //3. Give an ip address to my server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // binding

    if(bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0){
        perror("Failed to bind");
        exit(EXIT_FAILURE);
    }

    // making my server to listen
    if(listen(server_fd, 10) < 0){
        perror("Listen Failed");
        close(server_fd);
        exit(EXIT_FAILURE); 
    }
    printf("Server is running and waiting for connections...\n");

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t addr_len = sizeof(client_addr);
        int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);
        
        if (client_fd >= 0) {
            handle_client(client_fd);
        }
    }


    close(server_fd);


    return 0;
}