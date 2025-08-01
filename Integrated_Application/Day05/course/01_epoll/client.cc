#include <my_header.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    // 1.创建客户端套接字
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);
    ERROR_CHECK(client_fd, -1, "socket");

    // 2.与服务器建立连接
    // 2.1 设置套接字的属性
    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = inet_addr("192.168.91.128");
    // 2.2 连接建立
    int ret = connect(client_fd, (const struct sockaddr *)&serveraddr, sizeof(serveraddr));
    ERROR_CHECK(ret, -1, "connect");
    printf("client connect server successful\n");
    
    sleep(10);

#if 0
    // 3.客户端与服务端进行通信
    // 3.1客户端发消息给服务器 
    const char *msg = "hello, server";
    int ret2 = send(client_fd, msg, strlen(msg), 0);
    ERROR_CHECK(ret2, -1, "send");
    
    // 3.2客户端接收服务器发来的消息
    // 指定用户态接收缓冲区
    char buf[1024] = "\0";
    int ret3 = recv(client_fd, buf, sizeof(buf), 0);
    ERROR_CHECK(ret3, -1, "recv");
    printf("client recv: %d bytes, content: %s\n", ret3, buf);
#endif
    // 4.通信完毕断开连接
    close(client_fd);
    return 0;
}

