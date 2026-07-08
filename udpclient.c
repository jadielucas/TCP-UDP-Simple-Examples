#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {

    int client_fd; //file descriptor for the client socket
    char *server_ip = "127.0.0.1"; //server IP address
    int server_port = 8080; //server port number
    
    struct sockaddr_in server_addr = {0}; //structure to hold server address information

    //Tries to create a UDP socket (SOCK_DGRAM)
    if((client_fd = socket(AF_INET, SOCK_DGRAM, 0)) < 0){
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    printf("Socket is successfully created!\n");

    server_addr.sin_family = AF_INET; //IPV4
    server_addr.sin_addr.s_addr = inet_addr(server_ip); //server IP address converted to network byte order
    server_addr.sin_port = htons(server_port); //server port number converted to network byte order

    char *buffer = "Hello from UDP Client!"; //message to be sent to the server

    socklen_t addr_len = sizeof(server_addr); //variable to store the size of the server address structure

    //Tries to send the message to the server
    if(sendto(client_fd, buffer, strlen(buffer), 0, (struct sockaddr *)&server_addr, addr_len) < 0){
        perror("sendto error");
        exit(EXIT_FAILURE);
    }

    close(client_fd); //Closes the socket file descriptor

    printf("Socket closed successfully!\n");

    return 0;
}