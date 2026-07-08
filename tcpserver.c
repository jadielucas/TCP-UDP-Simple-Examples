#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {

    int server_fd, client_fd;
    int sv_port_num = 8080;

    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;

    if((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0){
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    int option = 1;

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, (const void *)&option , sizeof(int));

    printf("Server successfully started on port: %d\n", sv_port_num);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(sv_port_num);

    if((bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr))) < 0){
        perror("Bind error");
        exit(EXIT_FAILURE);
    }

    printf("Server successfully binded to port: %d\n", sv_port_num);

    if((listen(server_fd, 3)) != 0){
        perror("Listen error");
        exit(EXIT_FAILURE);
    }

    printf("Server is now listening on port: %d\n", sv_port_num);

    int addr_len = sizeof(client_addr);

    if((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t *)&addr_len)) < 0){
        perror("Accept error");
        exit(EXIT_FAILURE);
    }

    printf("Connection success!\n");
    printf("Client IP: %s\n", inet_ntoa(client_addr.sin_addr));
    printf("Client Port: %d\n", ntohs(client_addr.sin_port));

    char buffer[1024] = {0};

    read(client_fd, buffer, sizeof(buffer));

    char *data = "HTTP/1.1 200 OK\nContent-Type: text/plain\nContent-Length: 12\n\nHello world!";

    write(client_fd, data, strlen(data));

    close(client_fd);
    close(server_fd);

    printf("Server closed successfully!\n");

    return 0;
}