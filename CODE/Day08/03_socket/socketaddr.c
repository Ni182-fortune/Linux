#include <my_header.h>

int main(int argc, char *argv[]){                                  
    char *port = "8080";
    char *ip = "192.168.91.128";
    struct sockaddr_in sock; // IPv4结构体
    sock.sin_family = AF_INET; // 地址类型
    sock.sin_port = htons(atoi(port)); // 端口
    // 把点分十进制的IP字符串转换为4字节的大端表示的IP
    sock.sin_addr.s_addr = inet_addr(ip);
    
    bind(1, (struct sockaddr *)&sock, sizeof(sock));
    return 0;
}

