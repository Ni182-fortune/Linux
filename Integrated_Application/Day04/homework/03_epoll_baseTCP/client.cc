#include <my_header.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <cstdlib>

int connect_to_server()
{
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(client_fd < 0)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    int ret = connect(client_fd, (const sockaddr*)&serveraddr, sizeof(serveraddr));
    if(ret <= 0)
    {
        perror("connect");
        close(client_fd);
        return -1;
    }
    printf("成功连接到服务器\n");
    return client_fd;
}

int main()
{

    int client_fd = connect_to_server();
    printf("client_fd = %d \n", client_fd);
    /* exit(0); */
    // 初始连接失败时进入重连循环
    if(client_fd < 0)
    {
        while(client_fd < 0)
        {
            printf("5秒后尝试重新连接..\n");
            sleep(5);
            client_fd = connect_to_server();
        }
    }

    fd_set readset;
    FD_ZERO(&readset);
    char buf[1024] = {0};

    while(1)
    {
        FD_ZERO(&readset);
        FD_SET(STDIN_FILENO, &readset);
        FD_SET(client_fd, &readset);
        
        int max_fd = (client_fd > STDIN_FILENO) ? client_fd : STDIN_FILENO;
        int readynum = select(max_fd + 1, &readset, NULL, NULL, NULL);
        if(readynum < 0)
        {
            perror("select");
            continue;
        }

        if(FD_ISSET(STDIN_FILENO, &readset))
        {
            memset(buf, 0, sizeof(buf));
            int ret = read(STDIN_FILENO, buf, sizeof(buf));
            printf("read %d bytes\n", ret);
            if(ret > 0)
            {
                if(buf[ret - 1] == '\n')
                {
                    buf[ret - 1] = '\0';
                }
                ret = send(client_fd, buf, strlen(buf), 0);
                printf("send %d bytes\n", ret);
            }
            else if(ret < 0)
            {
                perror("read");
            }
        }

        if(FD_ISSET(client_fd, &readset))
        {
            memset(buf, 0, sizeof(buf));
            int ret = recv(client_fd, buf, sizeof(buf) - 1, 0);
            if(ret <= 0)
            {
                printf("与服务器连接断开,尝试重新连接...\n");
                close(client_fd);

                // 服务端尝试重新建立连接
                // 进入重连循环
                while(true)
                {
                    client_fd = connect_to_server();
                    // 连接成功直接跳出while
                    if(client_fd >= 0)
                    {
                        printf("重新连接成功\n");
                        break;
                    }
                    printf("重新连接失败,5秒后重试...\n");
                    sleep(5);
                }

                // 重新执行整个负责监听的程序
                continue;
            }
            /* if(ret == 0) */
            /* { */
            /*     break; */
            /* } */
            printf("client recv from server %d bytes\n, %s", ret, buf);
        }
    }
    
    close(client_fd);
    return 0;
}
