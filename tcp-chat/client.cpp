#include <iostream>
#include <cstdio>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main() {
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == -1) {
        perror("Client Socket Error");

        return 1;
    }

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    int serverConnect = connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress));
    
    if (serverConnect == -1) {
        perror("Client to Server connect Error");

        close(clientSocket);
        return 1;
    }

    const char* testMessage = "Hello\n";
    const char* testMessage2 = "World\n";
    ssize_t sendToServer = send(clientSocket, testMessage, strlen(testMessage), 0);
    ssize_t sendToServer2 = send(clientSocket, testMessage2, strlen(testMessage2), 0);

    if (sendToServer == -1 || sendToServer2) {
        perror("Client send Error");

        close(clientSocket);
        return 1;
    }

    // if (sendToServer == -1) {
    //     perror("Client send Error");

    //     close(clientSocket);
    //     return 1;
    // } else {
    //     std::cout << "Message sended to server" << '\n';

    //     char buffer[1025] = {0};
    //     ssize_t serverRecv = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

    //     if (serverRecv == -1) {
    //         perror("Receiving message from server error");

    //         close(clientSocket);
    //         return 1;
    //     } else if (serverRecv == 0) {
    //         perror("Connection closed");

    //         close(clientSocket);
    //         return 1;
    //     } else if (serverRecv > 0) {
    //         buffer[serverRecv] = '\0';

    //         std::cout << "Message from server: " << buffer << '\n';
    //     }
    // }

    close(clientSocket);
}