#include <my_header.h>
#include <cstdlib>
#include <sys/epoll.h>
#include <errno.h>
#include <asm-generic/socket.h>


#define MAX_EVENTARRAY_SIZE 100
#define EPOLL_TIMEOUT 5000

/* struct UserInfo */
/* { */
/*     int sockfd; */
/*     char name[20]; */
/* }; */

int main()
{
    // 1.创建服务器端监听套接字
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(listen_fd < 0)
    {
        perror("socket");
        return EXIT_FAILURE;
    }
    printf(">> listen_fd: %d\n", listen_fd);

    // 设置套接字:网络地址可以重用
    int on = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on));
    
    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // 2.绑定网络地址
    int ret = bind(listen_fd, (const struct sockaddr*)&serveraddr, sizeof(serveraddr));
    if(ret < 0)
    {
        perror("bind");
        close(listen_fd);
        return EXIT_FAILURE;
    }

    // 3.监听新连接的到来
    ret = listen(listen_fd, 12800);
    if(ret < 0)
    {
        perror("listen");
        close(listen_fd);
        return EXIT_FAILURE;
    }

    // 4.创建epoll的实例
    int epoll_fd = epoll_create1(0);
    if(epoll_fd <0)
    {
        perror("epoll_create1");
        close(listen_fd);
        return EXIT_FAILURE;
    }

    printf(">> epoll_fd: %d\n", epoll_fd);
    
    /* struct UserInfo userInfo; */
    /* userInfo.sockfd = listen_fd; */
    /* strcpy(userInfo.name, "wangdao"); */

    // 5. epoll添加对listen_fd的监听
    struct epoll_event event;
    memset(&event, 0, sizeof(event));
    event.data.fd = listen_fd;
    event.events = EPOLLIN; // 对listen_fd上的读事件进行监听
    ret = epoll_ctl(epoll_fd, EPOLL_CTL_ADD, listen_fd, &event);
    if(ret < 0)
    {
        perror("epoll_ctl");
        close(listen_fd);
        close(epoll_fd);
        return EXIT_FAILURE;
    }

    // 6.事件循环,不断对事件进行监听
    // 6.1先创建epoll_event数组
    struct epoll_event eventArray[MAX_EVENTARRAY_SIZE] = {0};
    while(1)
    {
        printf("befor epoll_wait\n");
        int readynum = epoll_wait(epoll_fd, eventArray, MAX_EVENTARRAY_SIZE, -1); // 无限等待
        if(readynum == -1 && errno == EINTR) // 中断
        {
            continue;
        }
        else if(readynum == -1)
        {
            perror("epoll_wait\n");
        }
        else if(0 == readynum)
        {
            printf("epoll timeout\n");
        }
        else 
        {
            printf(" >> readynum: %d\n", readynum);
            
            for(int i = 0; i < readynum; ++i)
            {
                // 遍历数组获取就绪的fd
                int fd = eventArray[i].data.fd;
                /* struct UserInfo *pret = (struct UserInfo*)eventArray[i].data.ptr; */
                /* int fd = pret->sockfd; */

                if(fd == listen_fd)
                {
                    // 6.1 有新连接过来
                    struct sockaddr_in clientaddr;
                    socklen_t len = sizeof(clientaddr);
                    int net_fd = accept(listen_fd, (struct sockaddr*)&clientaddr, &len);
                    if(net_fd < 0)
                    {
                        perror("accept");
                    }

                    // 6.2新连接信息的打印
                    printf("con %d tcp [%s:%d --> %s:%d] has connected.\n",
                           net_fd,
                           inet_ntoa(serveraddr.sin_addr),
                           ntohs(serveraddr.sin_port),
                           inet_ntoa(clientaddr.sin_addr),
                           ntohs(clientaddr.sin_port));

                    // 6.3 epoll对net_fd进行读事件的监听
                    event.data.fd = net_fd;
                    // 采用边缘触发
                    event.events = EPOLLIN | EPOLLET;
                    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, net_fd, &event);
                    
                }
                else 
                {
                    // net_fd 已建立好的连接上有读事件就绪
                    char buf[128] = {0};
                    printf("process recv operation\n");
                    // 6.4 查看内核缓冲区的数据量
                    ret = recv(fd, buf, sizeof(buf), MSG_PEEK);
                    if(ret == 0)
                    {
                        // 6.6表示连接已经断开了
                        event.data.fd = fd;
                        // 从epoll监听的红黑树上删除
                        epoll_ctl(epoll_fd, EPOLL_CTL_DEL, fd, &event);
                        close(fd);
                        printf("connect %d has closed\n", fd);
                        continue;
                    }

                    printf("contents %d bytes.\n", ret);
                    if(ret >= 20)
                    {
                        // 此时从内核缓冲区拿走数据
                        ret = recv(fd, buf, sizeof(buf), 0);

                        // 6.5连接正常的情况下
                        printf("server recv %d bytes, content: %s\n", ret, buf);
                        // 服务器回显客户端的信息
                        ret = send(fd, buf, strlen(buf), 0);
                        printf("send %d bytes\n", ret);
                    }

                }

            }

        }


    }

    close(epoll_fd);
    close(listen_fd);
    return 0;

}

