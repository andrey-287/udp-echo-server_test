#include <iostream>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <fstream>
#include <ctime>

void log(std::ofstream& logfile, const std::string& msg)
{
    std::time_t now = std::time(nullptr);
    std::string timestamp = std::ctime(&now);
    timestamp.pop_back();
    logfile << "[" << timestamp << "] " << msg << std::endl;
}

int main(int argc, char* argv[])
{
    if (argc < 2) {
        return 1;
    }

    std::ofstream logfile("/app/logs/client.log", std::ios::app);

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;

    int status = getaddrinfo("server", "8000", &hints, &res);

    struct sockaddr_in serverAddr;
    memcpy(&serverAddr, res->ai_addr, res->ai_addrlen);
    freeaddrinfo(res);

    const char* msg = argv[1];
    sendto(sockfd, msg, strlen(msg), 0, (struct sockaddr*)&serverAddr, sizeof(serverAddr));

    char buffer[1024];
    socklen_t addr_len = sizeof(serverAddr);
    int n = recvfrom(sockfd, buffer, sizeof(buffer)-1, 0, (struct sockaddr*)&serverAddr, &addr_len);
    buffer[n] = '\0';
    std::string msg_log = "Received echo: " + std::string(buffer);
    log(logfile, msg_log);
    std::cout << msg_log << std::endl;

    return 0;
}