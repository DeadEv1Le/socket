#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 15660
#define SERVER_IP "35.231.135.79"
#define BUFFER_SIZE 1024

int connect_to_server(const char *ip, int port) {
    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("Socket creation failed");
        return -1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);

    if (inet_pton(AF_INET, ip, &server_addr.sin_addr) <= 0) {
        perror("Invalid IP address");
        close(sock_fd);
        return -1;
    }

    if (connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sock_fd);
        return -1;
    }

    return sock_fd;
}

void reverse_string(char *str) {
    if (!str) return;
    int i = 0;
    int j = (int)strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

ssize_t send_line(int fd, const char *msg) {
    char out_buf[BUFFER_SIZE];
    snprintf(out_buf, sizeof(out_buf), "%s\n", msg);
    return send(fd, out_buf, strlen(out_buf), MSG_NOSIGNAL);
}

ssize_t recv_line(int fd, char *buf, size_t size) {
    ssize_t bytes = recv(fd, buf, size - 1, 0);
    if (bytes > 0) {
        buf[bytes] = '\0';
        buf[strcspn(buf, "\r\n")] = '\0';
    }
    return bytes;
}

int main() {
    int server_fd = connect_to_server(SERVER_IP, PORT);
    if (server_fd < 0) {
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];

    printf("Sending: Hosep\n");
    if (send_line(server_fd, "Hosep") < 0) {
        perror("Failed to send name");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (recv_line(server_fd, buffer, sizeof(buffer)) <= 0) {
        perror("Failed to receive response");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    printf("Received: %s\n", buffer);

    reverse_string(buffer);
    printf("Sending reversed: %s\n", buffer);
    if (send_line(server_fd, buffer) < 0) {
        perror("Failed to send reversed string");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (recv_line(server_fd, buffer, sizeof(buffer)) > 0) {
        printf("Final Response: %s\n", buffer);
    }

    close(server_fd);
    return 0;
}