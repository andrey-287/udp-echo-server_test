#include <iostream>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in serverAddr, clientAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8000);

    bind(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr));

    std::cout << "Echo server running on port 8000\n";

    char buffer[1024];
    socklen_t len = sizeof(clientAddr);

    while (true) {
        int n = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0, (struct sockaddr*)&clientAddr, &len);
        buffer[n] = '\0';
        std::cout << "Received: " << buffer << " from " << inet_ntoa(clientAddr.sin_addr) << ":" << ntohs(clientAddr.sin_port) << std::endl;

        sendto(sockfd, buffer, n, 0, (struct sockaddr*)&clientAddr, len);
    }

    close(sockfd);
    return 0;
}