#include <stdio.h>      // I/O (printf, sscanf)
#include <stdlib.h>     // Utils (exit)
#include <string.h>     // Memory/String (memset, strncmp)
#include <unistd.h>     // Unix Calls (close, read, write)

#include <sys/socket.h> // Sockets (socket, bind, accept...)
#include <arpa/inet.h>  // Internet Addr (sockaddr_in, htons, inet_pton)

#define PORT 8080
#define BUFFER_SIZE 1024
void client_handler(int client_fd){
    printf("Server accepted the client\n");

    char passwd[10] = "barevAper";
    char rec_buffer[BUFFER_SIZE];
    char send_buffer[BUFFER_SIZE];

    int access_flag = 1;

    ssize_t bytes_read;

    while((bytes_read = recv(client_fd, rec_buffer, sizeof(rec_buffer) - 1, 0)) > 0){
        rec_buffer[bytes_read] = '\0';
        
        rec_buffer[strcspn(rec_buffer, "\r\n")] = '\0';        
        access_flag = strcmp(rec_buffer, passwd); 
        
        if(access_flag){
            snprintf(send_buffer, sizeof(send_buffer), "Declined!\n");
        }else{
            snprintf(send_buffer, sizeof(send_buffer), "Accepted!\n");
        }
            
        if (send(client_fd, send_buffer, strlen(send_buffer), MSG_NOSIGNAL) < 0) {
            perror("Failed to send");
            break; 
        }
    } 

    printf("Client disconnected.\n");
    close(client_fd);
    
}

int main(){ 

    int server_fd; 
    if((server_fd =  socket(AF_INET, SOCK_STREAM, 0)) < 0){
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    struct sockaddr_in server_adr;
    memset(&server_adr, 0, sizeof(server_adr));
    server_adr.sin_family = AF_INET; 
    server_adr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_adr.sin_port = htons(PORT);

    if(bind(server_fd, (struct sockaddr*)&server_adr, sizeof(server_adr)) < 0){
        perror("bind fail");
        exit(EXIT_FAILURE);
    }

    

    if(listen(server_fd, 10) < 0){
        perror("Listen Failed");
        close(server_fd);
        exit(EXIT_FAILURE); 
    }

    printf("Server is listenning...\n");

    while(1){ 
         struct sockaddr_in client_addr;
        socklen_t addr_len = sizeof(client_addr);
        int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);

        if(client_fd >= 0){
            client_handler(client_fd);
        }
    }
    
    close(server_fd);

    return 0; 
}