#include <my_header.h>
#include <cstdlib>
#include <sys/select.h>
#include <unistd.h>

int main()
{
    // 1.创建客户端套接字
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(client_fd < 0)
    {
        perror("socket");
        return EXIT_FAILURE;
    }
    
    // 2.进行connect操作
    // 创建用于存储服务器的网络地址信息
    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    int ret = connect(client_fd, (const struct sockaddr *)&serveraddr, sizeof(serveraddr));
    if(ret < 0)
    {
        perror("connect");
        close(client_fd);
        return EXIT_FAILURE;
    }

    printf("client connect server successful\n");

    // 通过select监听client_fd和标准输入
    fd_set readset;
    FD_ZERO(&readset);
    char buf[1024] = {0};

    while(1)
    {
        FD_ZERO(&readset);
        FD_SET(client_fd, &readset);
        FD_SET(STDIN_FILENO, &readset);

        int readynum = select(client_fd + 1, &readset, NULL, NULL, NULL);
        /* printf("select readynum = %d\n", readynum); */

        if(FD_ISSET(STDIN_FILENO, &readset))
        {
            // 监听到了标准输入
            memset(buf, 0, sizeof(buf));
            // 使用read接收数据时,会包含'\n'
            ret = read(STDIN_FILENO, buf, sizeof(buf));
            printf("read %d bytes\n", ret);
            // 发送给服务器
            ret = send(client_fd, buf, strlen(buf), 0);
            printf("send %d bytes\n", ret);
        }

        if(FD_ISSET(client_fd, &readset))
        {
            // 服务器端给客户发送数据
            memset(buf, 0, sizeof(buf));
            ret = recv(client_fd, buf, sizeof(buf), 0);
            if(ret == 0)
            {
                break;
            }
            printf("client recv from server: %d bytes:  %s \n", ret, buf);
        }

    }
    
    // 断开连接
    close(client_fd);
    return 0;
}
