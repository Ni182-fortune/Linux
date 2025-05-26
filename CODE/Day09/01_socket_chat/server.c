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
    while(1){
        char buf[100] = {0};
        recv(net_fd, buf, sizeof(buf), 0);
        printf("buf: %s\n", buf);
        bzero(buf, sizeof(buf));
        read(STDIN_FILENO, buf, sizeof(buf));
        send(net_fd, buf, sizeof(buf), 0);
    }
    close(sock_fd);
    return 0;
}

