#include <iostream>
#include <sys/socket.h>
#include <sys/epoll.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_EVENTS 1024

int setnonblocking(int _sock)
{
    int flags = fcntl(_sock, F_GETFL, 0);

    if (flags == -1)
        return -1;  // error

    return fcntl(_sock , F_SETFL , flags | O_NONBLOCK);
}

int main()
{
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if(sockfd == -1)
        throw "socket";

    char IP[] = "127.0.0.1";
    int port = 8888;
    
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(IP);
    server_addr.sin_port = htons(port);

    if(bind(sockfd, (sockaddr*)&server_addr, sizeof(server_addr)) < 0)
    {
        throw "bind";
    }

    if(listen(sockfd, SOMAXCONN) < 0)
    {
        throw "listen";
    }

    std::cout << "App Running at: " << IP << ":" << port << std::endl;

    int epollfd = epoll_create1(0);
    if(epollfd == -1){
        std::cout << "Epoll create error \n";
        close(sockfd);
        return 1;
    }

    setnonblocking(sockfd);
    
    epoll_event ev {}, events[MAX_EVENTS];
    

    ev.data.fd = sockfd;
    ev.events = EPOLLIN;
    epoll_ctl(epollfd, EPOLL_CTL_ADD, sockfd, &ev);

    while (true) {
        int nfds = epoll_wait(epollfd, events, MAX_EVENTS, -1);
        if (nfds == -1) {
            perror("epoll_wait");
            break;
        }

        for (int i = 0; i < nfds; ++i) {
            int fd = events[i].data.fd;

            if (fd == sockfd) {
                sockaddr_in client_addr{};
                socklen_t client_len = sizeof(client_addr);

                while (true) {
                    int client_fd = accept(sockfd, (sockaddr*)&client_addr, &client_len);
                    if (client_fd == -1) break; // EAGAIN/EWOULDBLOCK

                    setnonblocking(client_fd);

                    epoll_event client_ev{};
                    client_ev.data.fd = client_fd;
                    client_ev.events = EPOLLIN | EPOLLET;
                    epoll_ctl(epollfd, EPOLL_CTL_ADD, client_fd, &client_ev);

                    std::cout << "New client: "
                              << inet_ntoa(client_addr.sin_addr) << ":"
                              << ntohs(client_addr.sin_port) << std::endl;
                }
            } else if (events[i].events & EPOLLIN) {
                char buffer[1024];
                while (true) {
                    ssize_t count = read(fd, buffer, sizeof(buffer) - 1);
                    if (count == -1) {
                        if (errno != EAGAIN) perror("read");
                        break;
                    } else if (count == 0) {
                        std::cout << "Client disconnected" << std::endl;
                        close(fd);
                        break;
                    } else {
                        buffer[count] = '\0';
                        std::cout << "Message: " << buffer << std::endl;

                        const char* msg = "Hello from server\n";
                        write(fd, msg, strlen(msg));
                    }
                }
            }
        }
    }
    close(sockfd);

    return 0;

}