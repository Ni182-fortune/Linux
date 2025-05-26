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

    while(1){
        char buf[100] = {0};
        read(STDIN_FILENO, buf, sizeof(buf));
        send(sock_fd, buf, sizeof(buf), 0);
        bzero(buf, sizeof(buf));
        recv(sock_fd, buf, sizeof(buf), 0);
        printf("buf: %s\n", buf);
    }
    close(sock_fd);
    return 0;
}

