#include <my_header.h>
#include <sys/select.h>
#include <cstdlib>
#include <unistd.h>

int main()
{
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(client_fd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");//代表本机地址
        
    int ret = connect(client_fd, (const struct sockaddr*)&serveraddr, sizeof(serveraddr));
    if(ret < 0) {
        perror("connect");
        close(client_fd);
        return EXIT_FAILURE;
    }
    printf("connect success\n");

    //通过select监听clientfd和标准输入
    fd_set readset;
    FD_ZERO(&readset);
    char buff[1024] = {0};

    while(1)
    {
        sleep(2);
        FD_ZERO(&readset);
        FD_SET(client_fd, &readset);
        FD_SET(STDIN_FILENO, &readset);

        int readynum = select(client_fd + 1, &readset, NULL, NULL, NULL);
        printf("select nready %d\n", readynum);
        
        if(FD_ISSET(STDIN_FILENO, &readset)) {
            //监听到了标准输入
            memset(buff, 0, sizeof(buff));//注意: 要经常做,防止有一些脏数据影响结果
            //注意：使用read接收数据时，会包含'\n'
            ret = read(STDIN_FILENO, buff, sizeof(buff));
            printf("read %d bytes.\n", ret);
            //发送给服务器
            //长度减1之后，不会发送'\n'
            ret = send(client_fd, buff, strlen(buff) - 1, 0);
            printf("send %d bytes.\n", ret);

            
        }
        if(FD_ISSET(client_fd, &readset)) {
                //服务器给客户端发数据了
                memset(buff, 0, sizeof(buff));//注意: 要经常做,防止有一些脏数据影响结果
                ret = recv(client_fd, buff, sizeof(buff), 0);
                printf("recv from server: %s, %d bytes.\n", buff, ret);
        }

    }

    // 断开连接
    close(client_fd);
    return 0;
}

