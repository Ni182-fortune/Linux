#include <my_header.h>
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

    // 2.1为建立连接做准备
    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    // 2.2 开始连接
    int ret = connect(client_fd, (const struct sockaddr*)&serveraddr, sizeof(serveraddr));
    if(ret < 0)
    {
        perror("connect");
        close(client_fd);
        return EXIT_FAILURE;
    }

    printf("client connect successful\n");

    // 3.通过select监听client_fd和标准输入
    fd_set readset;
    FD_ZERO(&readset);
    char buf[1024] = {0};
    
    while(1)
    {
        FD_ZERO(&readset);
        FD_SET(STDIN_FILENO, &readset);
        FD_SET(client_fd, &readset);
        
        // 通过select函数获取就绪的fd数量
        // int select(int nfds, fd_set *readfds, 
        //          fd_set *writefds, fd_set *exceptfds, struct timeval *timeout);
        int readynum = select(client_fd + 1, &readset, NULL, NULL, NULL);
        printf("readynum = %d\n", readynum);

        // 4.开始监听标准输入
        if(FD_ISSET(STDIN_FILENO, &readset))
        {
            memset(buf, 0, sizeof(buf));
            // 注意:在使用read接收的数据中会含有'\n'
            ret = read(STDIN_FILENO, buf, sizeof(buf));
            printf("client read %d bytes\n", ret);
            // 发送给服务器
            // 长度减1之后,不会发送'\n'
            // 在发送前检查有效消息长度
            int msg_len = strlen(buf);
            if (msg_len > 1) {  // 至少有一个实际字符+换行符
                ret = send(client_fd, buf, msg_len - 1, 0);  // 去掉换行符
            } else {
                continue;  // 忽略空行
            }

            /* ret = send(client_fd, buf, strlen(buf) - 1, 0); */
            /* printf("client send %d bytes", ret); */
        }

        // 5.服务器给客户端发数据
        if(FD_ISSET(client_fd, &readset))
        {
            memset(buf, 0, sizeof(buf));
            ret = recv(client_fd, buf, sizeof(buf), 0);
            if(ret == 0)
            {
                break;
            }
            printf("client recv from server: %d bytes, %s\n", ret, buf);
        }
    

    }
    // 断开连接
    close(client_fd);
    return 0;
}
