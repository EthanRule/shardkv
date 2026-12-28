#include "core.h"
#include <stdio.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h> // read(), write(), close()
#define MAX 80
#define PORT 8080
#define SA struct sockaddr

// Function designed for chat between client and server.
void func(int client_connection)
{
    char buffer[MAX];

    for (;;) {
        bzero(buffer, MAX);
        read(client_connection, buffer, sizeof(buffer));
        bzero(buffer, MAX);
        int n = 0;
        while ((buffer[n++] = getchar()) != '\n');
        write(client_connection, buffer, sizeof(buffer));
        if (strncmp("exit", buffer, 4) == 0) {
            std::cout << "Server Exit..." << "\n";
            break;
        }
    }
}

void Core::run() {
    int sockfd, connfd;
    socklen_t len;
    struct sockaddr_in6 servaddr, cli;

    sockfd = socket(AF_INET6, SOCK_STREAM, 0);
    assert(sockfd != -1 && "socket creation failed");

    bzero(&servaddr, sizeof(servaddr));

    // assign IP, PORT
    servaddr.sin6_family = AF_INET6;
    servaddr.sin6_addr = in6addr_any;
    servaddr.sin6_port = htons(PORT);

    if ((bind(sockfd, (SA*)&servaddr, sizeof(servaddr))) != 0) {
        printf("socket bind failed..."); // Currently failing here
        exit(0);
    } else {
        printf("Socket successfully binded..\n");
    }

    if ((::listen(sockfd, 5)) != 0) {
        printf("Listen failed...\n");
        exit(0);
    } else {
        printf("Server listening...\n");
    }
    len = sizeof(cli);

    connfd = accept(sockfd, (SA*)&cli, &len);
    if (connfd < 0) {
        printf("server accept failed...\n");
        exit(0);
    } else {
        printf("server accept the client...\n");
    }

    func(connfd);

    close(sockfd);
}

void Core::executeCommand(Command command) {
    undo.push_back(command);
    // push a notification with a command to hashtable
}

void Core::undoCommand() {

}

void Core::redoCommand() {

}
