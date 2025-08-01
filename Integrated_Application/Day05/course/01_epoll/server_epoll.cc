#include <my_header.h>
#include <sys/types.h>
#include <asm-generic/socket.h>
#include <sys/epoll.h>
#include <cstdlib>
#include <cerrno>

#define MAX_EVENTARRAY_SIZE 100
#define EPOLL_TIMEOUT 5000

struct UserInfo
{
    int sock_fd;
    char name[20];
};


int main()
{
    // 1.创建服务器端监听的套接字
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    ERROR_CHECK(listen_fd, -1, "socket");
    printf(">> server listen_fd: %d\n", listen_fd);
    
    // 2. 绑定网络地址
    // 2.1设置套接字属性,设置网络地址可以重用
    int on = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on));
    
    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = inet_addr("192.168.91.128");

    // 2.2开始绑定
    int ret = bind(listen_fd, (const struct sockaddr *)&serveraddr, sizeof(serveraddr));
    ERROR_CHECK(ret, -1, "bind");

    // 3.监听新连接的到来
    int ret2 = listen(listen_fd, 1);
    ERROR_CHECK(ret2, -1, "listen");

    // 4.创建epoll的实例
    int epoll_fd = epoll_create1(0);
    ERROR_CHECK(epoll_fd, -1, "epoll_create1");
    printf(">> epoll_fd: %d\n", epoll_fd);
    
#if 1
    struct UserInfo userInfo;
    userInfo.sock_fd = listen_fd;
    strcpy(userInfo.name, "wangdao");

#endif


    // 5.epoll添加对listen_fd事件的监听
    struct epoll_event event;
    memset(&event, 0, sizeof(event));
    event.data.fd = listen_fd;
    event.events = EPOLLIN;
    // 对listen_fd上的读事件进行监听
    int ret3 = epoll_ctl(epoll_fd, EPOLL_CTL_ADD, listen_fd, &event);
    ERROR_CHECK(ret3, -1, "epoll_ctl");

    // 6.事件循环,不断的对事件进行监听
    // 6.1创建用户态的数组拷贝内核态的就绪链表中就绪的fd
    struct epoll_event eventArray[MAX_EVENTARRAY_SIZE] = {0};
    while(1)
    {
        printf("<< before epoll_wait <<\n");
        sleep(3);
        // 已就绪的文件描述符数量
        int readynum = epoll_wait(epoll_fd, eventArray, MAX_EVENTARRAY_SIZE, EPOLL_TIMEOUT);
        if(readynum == -1 && errno == EINTR)
        {
            //被信号影响
            continue;
        } 
        else if(readynum == -1)
        {
            perror("epoll_wait");
        }
        else if(0 == readynum)
        {
            printf("epoll timeout\n");
        }
        else 
        {
            printf(">> readynum = %d\n", readynum);
            
            // readynum > 0时,就有文件描述符就绪
            for(int i = 0; i < readynum; ++i)
            {
                // 遍历数组获取就绪的文件描述符fd
                int fd = eventArray[i].data.fd;
                /* struct UserInfo *pret = (struct UserInfo*)eventArray[i].data.ptr; */
                /* int fd = pret->sock_fd; */

                // listen_fd的值为3
                if(fd == listen_fd)
                {
                    // 6.1有新连接过来
                    struct sockaddr_in clientaddr;
                    socklen_t len = sizeof(clientaddr);
                    int net_fd = accept(listen_fd, (struct sockaddr *)&clientaddr, &len);
                    if(net_fd < 0)
                    {
                        perror("accept");
                    }

                    // 6.2新连接信息的打印
                    printf("connect %d tcp[%s:%d --> %s:%d] has connected.\n",
                           net_fd,
                           inet_ntoa(serveraddr.sin_addr),
                           ntohs(serveraddr.sin_port),
                           inet_ntoa(clientaddr.sin_addr),
                           ntohs(clientaddr.sin_port));

                    // 6.3 epoll对net_fd进行读事件的监听
                    event.data.fd = net_fd;
                    event.events = EPOLLIN;
                    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, net_fd, &event);
                }
                else 
                {
                    // net_fd已经建立好的连接上有读事件就绪
                    char buf[128] = {0};
                    // 6.4接收数据
                    int ret4 = recv(fd, buf, sizeof(buf), 0);
                    if(0 == ret4)
                    {
                        // 6.6表示连接已经断开了
                        event.data.fd = fd;
                        // 并将其从epoll监听的红黑树上删除
                        epoll_ctl(epoll_fd, EPOLL_CTL_DEL, fd, &event);
                        close(fd);

                        printf("connect %d has closed\n", fd);
                        continue;
                    }
                    // 6.5连接正常的情况下
                    printf("server recv: %d bytes, content: %s\n", ret4, buf);
                    // 服务器回显客户端的信息
                    ret4 = send(fd, buf, strlen(buf), 0);
                    printf("server send %d bytes.\n", ret4);

                }
            }

        }

    }
    
    close(epoll_fd);
    close(listen_fd);

    return 0;
}

