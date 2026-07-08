#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {

    int server_fd, client_fd; //server and client file descriptors
    int sv_port_num = 8080; //server port (8080 for tests)

    struct sockaddr_in server_addr; //this structure contains the server address information
    struct sockaddr_in client_addr; //this structure contains the client address information

    //Tries to create a TCP socket (SOCK_STREAM)
    if((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0){
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    int option = 1;

    //Sets the socket option to allow reuse of the address and port (prevent "Address already in use" error)
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, (const void *)&option , sizeof(int));

    printf("Server successfully started on port: %d\n", sv_port_num);

    server_addr.sin_family = AF_INET; //IPV4
    server_addr.sin_addr.s_addr = INADDR_ANY; //accept any addresses
    server_addr.sin_port = htons(sv_port_num); //server port number converted to network byte order

    //Tries to bind the socket to the specified port number and address
    if((bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr))) < 0){
        perror("Bind error");
        exit(EXIT_FAILURE);
    }

    printf("Server successfully binded to port: %d\n", sv_port_num);

    //Tries to listen for incoming connections on the specified port
    if((listen(server_fd, 3)) != 0){
        perror("Listen error");
        exit(EXIT_FAILURE);
    }

    printf("Server is now listening on port: %d\n", sv_port_num);

    int addr_len = sizeof(client_addr); //variable to store the size of the client address structure

    //Tries to accept an incoming connection from a client
    if((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t *)&addr_len)) < 0){
        perror("Accept error");
        exit(EXIT_FAILURE);
    }

    printf("Connection success!\n");
    printf("Client IP: %s\n", inet_ntoa(client_addr.sin_addr)); //prints the client's IP address in dotted-decimal format
    printf("Client Port: %d\n", ntohs(client_addr.sin_port)); //prints the client's port number in host byte order

    char buffer[128] = {0}; //buffer to store the received data from the client

    read(client_fd, buffer, sizeof(buffer)); //reads data from the client socket and stores it in the buffer

    char *data = "HTTP/1.1 200 OK\nContent-Type: text/plain\nContent-Length: 12\n\nHello world!"; //HTTP response message to be sent to the client

    write(client_fd, data, strlen(data)); //writes the HTTP response message to the client socket

    close(client_fd); //closes the client socket file descriptor
    close(server_fd); //closes the server socket file descriptor

    printf("Server closed successfully!\n");

    return 0;
}