#include <iostream>
#include <sys/socket.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    bzero(&server_addr, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(8888);

    //bind(sockfd, (sockaddr*)&server_addr, sizeof(server_addr));

    //listen(sockfd, SOMAXCONN);

    //std::cout << "App Running at: " << IP << ":" << port << std::endl;

    connect(sockfd, (sockaddr*)&server_addr, sizeof(server_addr));
    

    
    int buffer_size = 1 << 10;
    char buffer[buffer_size] = {0};
    fgets(buffer, sizeof(buffer), stdin);
    ssize_t write_bytes = write(sockfd, buffer, sizeof(buffer));
    //std::cout << "Message from client: " << buffer << std::endl;;
    
    bzero(&buffer, sizeof(buffer));
    ssize_t read_bytes = read(sockfd, buffer, sizeof(buffer));
    std::cout << "Message from server: " << buffer << std::endl;
    

    return 0;

}