#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BACKLOG 10 //Maximum number of pending connections in the queue

/*
 * Structure to hold client information
 */
typedef struct client_info_t {
        int client_fd;
        struct sockaddr_in client_addr;
} client_info_t;

int server_fd; //server file descriptor

/*
 * Function: signal_handler
 * ------------------------
 * Handles the signal events for graceful shutdown.
 *
 * signal_number: The signal number received.
 */

void signal_handler(int signal_number){
    close(server_fd); //Close the server socket to stop accepting new connections
    exit(EXIT_SUCCESS);
}

/*

 * Function: handle_client
 * -----------------------
 * Handles the communication with a connected client in a separate thread.
 *
 * arg: A pointer to a client_info_t structure containing the client's socket file descriptor and address information.
 *
 * returns: NULL
*/

void *handle_client(void *arg) {

    pthread_detach(pthread_self()); //detaches the thread to allow for automatic resource cleanup when it terminates

    client_info_t *client_info = (client_info_t *)arg; //Cast the argument to a pointer to client_info_t structure
    int client_socket = client_info->client_fd; //Copy the client socket file descriptor from the client_info structure
    struct sockaddr_in client_addr = client_info->client_addr; //Copy the client address information from the client_info structure

    char client_ip[INET_ADDRSTRLEN]; //Buffer to hold the client's IP address in string format (INET_ADDRSTRLEN is defined in <arpa/inet.h> and is large enough to hold the string representation of an IPv4 address)

    //Convert the client's IP address from binary to string format and store it in client_ip buffer (inet_ntop it's a safer alternative to inet_ntoa because it are thread-safe)
    if(inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof client_ip) == NULL){
        perror("Client IP conversion failed!");
        strcpy(client_ip, "0.0.0.0"); //Fallback to a default IP address in case of an error
    }
    
    free(arg); //Free the allocated memory for client_info structure

    printf("Client %s, connected!\n", client_ip);

    close(client_socket); //Close the client socket after handling the communication (in this case, just a connection acknowledgment)

    return NULL;
}

int main() {

    pthread_t thread; //Thread identifier for the client handling threads
    int sv_port_num = 8080; //server port (8080 for tests)
    client_info_t *client_info; //stores client socket and address
    socklen_t addr_len; //stores the size of the client address structure

    struct sockaddr_in server_addr; //this structure contains the server address information

    //Tries to create a TCP socket (SOCK_STREAM)
    if((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0){
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    int option = 1;

    //Sets the socket option to allow reuse of the address and port (prevent "Address already in use" error)
    if(setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, (const void *)&option , sizeof(int)) < 0){
        perror("setsockopt error");
        exit(EXIT_FAILURE);
    }

    printf("Server fd successfully created on port: %d\n", sv_port_num);

    memset(&server_addr, 0, sizeof(server_addr)); //Fills the server address structure with zeros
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
    if((listen(server_fd, BACKLOG)) != 0){
        perror("Listen error");
        exit(EXIT_FAILURE);
    }

    printf("Server is now listening on port: %d\n", sv_port_num);

    /* Set up signal handlers to ignore SIGPIPE and handle SIGTERM and SIGINT for graceful shutdown */
    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal");
        exit(EXIT_FAILURE);
    }
    if (signal(SIGTERM, signal_handler) == SIG_ERR) {
        perror("signal");
        exit(EXIT_FAILURE);
    }
    if (signal(SIGINT, signal_handler) == SIG_ERR) {
        perror("signal");
        exit(EXIT_FAILURE);
    }

    /* Main server loop to accept incoming connections and create threads to handle them */
    while(1){

        void *client_memory = malloc(sizeof *client_info); //Allocate memory for client_info structure
        client_info = (client_info_t *)client_memory; //Cast the allocated memory to client_info_t pointer

        if(!client_info){
            perror("malloc error");
            continue;
        }

        addr_len = sizeof(client_info->client_addr);

        //Accepts an incoming connection and stores the client socket and address information in client_info structure
        if((client_info->client_fd = accept(server_fd, (struct sockaddr *)&client_info->client_addr, &addr_len)) < 0){
            perror("accept error");
            free(client_info); //Free the allocated memory for client_info structure in case of an error
            continue;
        }

        //Creates a new thread to handle the client connection, passing the client_info structure as an argument
        if(pthread_create(&thread, NULL, handle_client, (void *)client_info) != 0){
            perror("Create thread error");
            free(client_info); //Free the allocated memory for client_info structure in case of an error
            close(client_info->client_fd); //Close the client socket in case of an error
            continue;
        }
        
    }

    return 0;
}