#include <iostream>
#include <cstdio>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main() {
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket == -1) {
        perror("Server Socket Error");

        return 1;
    }

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    int serverBind = bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress));

    if (serverBind == -1) {
        perror("Server Bind Error");

        close(serverSocket);
        return 1;
    }

    int serverListen = listen(serverSocket, 1);

    if (serverListen == -1) {
        perror("Server Listen Error");

        close(serverSocket);
        return 1;
    } else {
        std::cout << "Waiting for connections..." << '\n';
    }

    int clientSocket = accept(serverSocket, nullptr, nullptr);

    if (clientSocket == -1) {
        perror("Client Socket Error");

        return 1;
    } else {
        std::cout << "Connection successful" << '\n';
    }

    char buffer[1024] = {0};
    ssize_t clientRecv = recv(clientSocket, buffer, sizeof(buffer), 0);
    std::cout << "Message from client: " << buffer << '\n';
    
    close(clientSocket);
    close(serverSocket);
}