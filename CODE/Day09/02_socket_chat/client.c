#include <my_header.h>

int main(int argc, char *argv[]){                                  
    char *port = "8080";
    char *ip = "192.168.91.128";
    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    ERROR_CHECK(sock_fd, -1, "socket");
    struct sockaddr_in sock;
    sock.sin_family = AF_INET;
    sock.sin_port = htons(atoi(port));
    sock.sin_addr.s_addr = inet_addr(ip);

    connect(sock_fd, (struct sockaddr *)&sock, sizeof(sock));
    
    char buf[100] = {0};
    while(1){
        fd_set set;
        FD_ZERO(&set);
        FD_SET(STDIN_FILENO, &set);
        FD_SET(sock_fd, &set);
        // 设置select函数
        select(sock_fd + 1, &set, NULL, NULL, NULL);
        
        if(FD_ISSET(STDIN_FILENO, &set)){
            bzero(buf,sizeof(buf));
            read(STDIN_FILENO, buf, sizeof(buf));
            send(sock_fd, buf, sizeof(buf), 0);
        }
        if(FD_ISSET(sock_fd, &set)){
            bzero(buf, sizeof(buf));
            ssize_t ret = recv(sock_fd, buf, sizeof(buf), 0);
            if(ret == 0){
                printf("通信结束\n");
                break;
            }
            printf("buf: %s\n", buf);
        }
    }
    close(sock_fd);
    return 0;
}

