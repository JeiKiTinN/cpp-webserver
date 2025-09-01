#include <iostream>
#include <sys/socket.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    char IP[] = "127.0.0.1";
    int port = 8888;
    
    struct sockaddr_in server_addr;
    bzero(&server_addr, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(IP);
    server_addr.sin_port = htons(port);

    bind(sockfd, (sockaddr*)&server_addr, sizeof(server_addr));

    listen(sockfd, SOMAXCONN);

    std::cout << "App Running at: " << IP << ":" << port << std::endl;


    //client?
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    bzero(&client_addr, sizeof(client_addr));

    int client_sockfd = accept(sockfd, (sockaddr*)&client_addr, &client_addr_len);

    std::cout << "New Client found! IP: " << inet_ntoa(client_addr.sin_addr) << ":" << ntohs(client_addr.sin_port) << std::endl;
    
    int buffer_size = 1 << 10;
    char buffer[buffer_size] = {0};
    ssize_t val = read(client_sockfd, buffer, buffer_size-1);
    std::cout << "Message from client: " << buffer << std::endl;;

    char message[] = "Hello from server";
    write(client_sockfd, message, strlen(message));
    std::cout << "Message sent" << std::endl;
    
    close(client_sockfd);
    close(sockfd);
    return 0;

}