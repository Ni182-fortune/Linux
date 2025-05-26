#include <my_header.h>

int main(int argc, char *argv[]){                                  
    char *port = "8080";
    char *ip = "0.0.0.0";
    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    ERROR_CHECK(sock_fd, -1, "socket");
    struct sockaddr_in sock;
    sock.sin_family = AF_INET;
    sock.sin_port = htons(atoi(port));
    sock.sin_addr.s_addr = inet_addr(ip);

    bind(sock_fd, (struct sockaddr *)&sock, sizeof(sock));
    
    listen(sock_fd, 10);

    int net_fd = accept(sock_fd, NULL, NULL);
    char buf[100] = {0};
    while(1){
        fd_set set;
        FD_ZERO(&set);
        FD_SET(STDIN_FILENO, &set);
        FD_SET(net_fd, &set);
        select(net_fd + 1, &set, NULL, NULL, NULL);

        if(FD_ISSET(net_fd, &set)){
            bzero(buf, sizeof(buf));
            ssize_t ret = recv(net_fd, buf, sizeof(buf), 0);
            if(ret == 0){
                printf("通信结束\n");
                break;
            }
            printf("buf: %s\n", buf);
        }
        if(FD_ISSET(STDIN_FILENO, &set)){
            bzero(buf, sizeof(buf));
            read(STDIN_FILENO, buf, sizeof(buf));
            send(net_fd, buf, sizeof(buf), 0);
        }
    }
    close(sock_fd);
    return 0;
}

