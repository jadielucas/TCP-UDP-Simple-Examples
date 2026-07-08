#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {

    int client_fd;
    char *server_ip = "127.0.0.1";
    int server_port = 8080;
    
    struct sockaddr_in server_addr = {0};

    if((client_fd = socket(AF_INET, SOCK_DGRAM, 0)) < 0){
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    printf("Socket is successfully created!\n");

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(server_ip);
    server_addr.sin_port = htons(server_port);

    char *buffer = "Hello from UDP Client!";

    socklen_t addr_len = sizeof(server_addr);

    if(sendto(client_fd, buffer, strlen(buffer), 0, (struct sockaddr *)&server_addr, addr_len) < 0){
        perror("sendto error");
        exit(EXIT_FAILURE);
    }

    close(client_fd);

    printf("Socket closed successfully!\n");

    return 0;
}