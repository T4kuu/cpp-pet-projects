#include <iostream>
#include <cstdio>
#include <cstring>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <thread>

void handleClient(int clientSocket) {
    while (true) {
        char buffer[1025] = {0};
        ssize_t clientRecv = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

        if (clientRecv == -1) {
            perror("Receiving message from client error");

            close(clientSocket);
            return;
        } else if (clientRecv == 0) {
            std::cout << "Client disconnected" << '\n';

            close(clientSocket);
            return;
        } else if (clientRecv > 0) {
            buffer[clientRecv] = '\0';

            std::cout << "Received bytes: " << clientRecv << '\n';
            std::cout << "Received data: [" << buffer << "]" << '\n';

            // const char* testMessage = "Test server message";
            // ssize_t sendToClient = send(clientSocket, testMessage, strlen(testMessage), 0);

            // if (sendToClient == -1) {
            //     perror("Server send Error");

            //     close(clientSocket);
            //     return;
            // } else {
            //     std::cout << "Message sended to client" << '\n';
            // }
        }
    }
    // close(clientSocket);
}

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

    while (true) {
        int clientSocket = accept(serverSocket, nullptr, nullptr);

        if (clientSocket == -1) {
            perror("Client Socket Error");

            close(serverSocket);
            return 1;
        } else {
            std::cout << "Connection successful" << '\n';
        }

        std::thread clientThread (handleClient, clientSocket);
        clientThread.detach();
    }
}