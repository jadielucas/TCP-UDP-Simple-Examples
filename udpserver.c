#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {

    int server_fd; //server file descriptor
    int sv_port_num = 8080; //server port (8080 for tests)

    struct sockaddr_in server_addr = {0}; //This structure contains the server address information
    struct sockaddr_in client_addr = {0}; //This structure contains the client address information

    //Tries to create a UDP socket (SOCK_DGRAM)
    if((server_fd = socket(AF_INET, SOCK_DGRAM, 0)) < 0){
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    int option = 1;

    //Sets the socket option to allow reuse of the address and port (prevent "Address already in use" error)
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, (const void *)&option , sizeof(int));

    printf("Socket is successfully created!\n");

    server_addr.sin_family = AF_INET; //IPV4
    server_addr.sin_addr.s_addr = INADDR_ANY; //accept any addresses
    server_addr.sin_port = htons(sv_port_num); //server port number converted to network byte order

    //Tries to bind the socket to the specified port number and address
    if((bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr))) < 0){
        perror("Bind error");
        exit(EXIT_FAILURE);
    }

    printf("Socket is successfully binded to port: %d\n", ntohs(server_addr.sin_port));

    char client_buffer[1024] = {0}; //buffer to store the data received from the client

    socklen_t client_addr_len = sizeof(client_addr); //variable to store the size of the client address structure

    //Waits for data from the client and stores it in the client_buffer
    if(recvfrom(server_fd, client_buffer, sizeof(client_buffer), 0, (struct sockaddr *)&client_addr, &client_addr_len) < 0){
        perror("recvfrom error");
        exit(EXIT_FAILURE);
    }

    printf("Data received: %s\n", client_buffer); //shows the data received from the client
    printf("Client IP: %s\n", inet_ntoa(client_addr.sin_addr)); //shows the IP address of the client
    printf("Client Port: %d\n", ntohs(client_addr.sin_port)); //shows the port number of the client

    /*

    if(sendto(server_fd, sv_buffer, sizeof(sv_buffer), 0, (struct sockaddr *)&client_addr, client_addr_len)){
        perror("sendto error");
        exit(EXIT_FAILURE);
    }

    */

    close(server_fd); //Closes the socket file descriptor

    printf("Socket closed successfully!\n");

    return 0;
}