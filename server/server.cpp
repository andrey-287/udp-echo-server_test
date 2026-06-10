#include <iostream>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>
#include <fstream>
#include <ctime>

void log(std::ofstream& logfile, const std::string& msg)
{
    std::time_t now = std::time(nullptr);
    std::string timestamp = std::ctime(&now);
    timestamp.pop_back();
    logfile << "[" << timestamp << "] " << msg << std::endl;
}

int main()
{
    std::ofstream logfile("/app/logs/server.log", std::ios::app);

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in serverAddr, clientAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8000);

    bind(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr));

    char buffer[1024];
    socklen_t len = sizeof(clientAddr);

    while (true) {
        int n = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0, (struct sockaddr*)&clientAddr, &len);
        buffer[n] = '\0';
        std::string msg = "Received: " + std::string(buffer) + " from " + inet_ntoa(clientAddr.sin_addr) + ":" + std::to_string(ntohs(clientAddr.sin_port));
        log(logfile, msg);
        std::cout << msg << std::endl;

        sendto(sockfd, buffer, n, 0, (struct sockaddr*)&clientAddr, len);
    }

    close(sockfd);
    return 0;
}