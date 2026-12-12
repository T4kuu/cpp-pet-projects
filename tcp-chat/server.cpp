#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main() {
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress));

    listen(serverSocket, 1);

    int clientSocket = accept(serverSocket, nullptr, nullptr);

    // try
    // {
    //     if (clientSocket != -1) {
    //         std::cout << "Connection successful";
    //     } else {
    //         throw(clientSocket);
    //     }
    // }
    // catch(int e)
    // {
    //     std::cerr << e << '\n';
    // }
    
    // close(clientSocket);
}