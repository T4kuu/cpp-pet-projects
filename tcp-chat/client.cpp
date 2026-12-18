#include <iostream>
#include <cstdio>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main() {
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    int serverConnect = connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress));
    
    if (serverConnect == -1) {
        perror("Client to Server connect Error");
    }

    const char* testMessage = "Test message";
    ssize_t sendToServer = send(clientSocket, testMessage, strlen(testMessage), 0);

    if (sendToServer == -1) {
        perror("Client send Error");

        close(clientSocket);
        return 1;
    } else {
        std::cout << "Message sended to server" << '\n';
    }

    close(clientSocket);
}