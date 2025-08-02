#include <my_header.h>
#include <sys/socket.h>
#include <sys/epoll.h>
#include <unistd.h>
#include <errno.h>

#define MAX_EVENTARRAY_SIZE 100
#define EVENT_TIMEOUT 1000;

int main()
{
    // 创建服务端监听的套接字fd
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(listen_fd < 0)
    {
        perror("socket");
        return EXIT_FAILURE;
    }
    
    // 设置网络重用
    int on = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on));
    // 配置网络信息
    sockaddr_in serveraddr;
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    // 绑定ip和端口
    int ret = bind(listen_fd, (struct sockaddr *)&serveraddr, sizeof(serveraddr));
    if(ret < 0)
    {
        perror("bind");
        close(listen_fd);
        return EXIT_FAILURE;
    }

    // 监听客户端的连接
    ret = listen(listen_fd, 100);
    if(ret < 0)
    {
        perror("listen");
        close(listen_fd);
        return EXIT_FAILURE;
    }
    
    // 创建epoll的实例,也是一个fd
    int epoll_fd = epoll_create1(0);
    if(epoll_fd < 0)
    {
        perror("epoll_create1");
        close(listen_fd);
        return EXIT_FAILURE;
    }

    // 创建单个监听事件
    struct epoll_event event;
    memset(&event, 0, sizeof(event));
    event.data.fd = listen_fd;
    event.events = EPOLLIN;
    ret = epoll_ctl(epoll_fd, EPOLL_CTL_ADD, listen_fd, &event);
    if(ret < 0)
    {
        perror("epoll_ctl");
        close(listen_fd);
        close(epoll_fd);
        return EXIT_FAILURE;
    }

    // 循环遍历整个监听事件数组
    struct epoll_event eventArray[MAX_EVENTARRAY_SIZE] = {0};
    while(1)
    {
        int readynum = epoll_wait(epoll_fd, eventArray, MAX_EVENTARRAY_SIZE, -1);
        if(readynum == -1 && errno == EINTR)
        {
            // 出现中断异常
            continue; 
        }
        else if(readynum == -1)
        {
            // 出现错误
            perror("epoll_wait");
        }
        else if(0 == readynum)
        {
            // 超时还没有监听到fd
            printf("epoll timeout\n");
        }
        else 
        {
            // 已经有就绪的fd了
            for(int i = 0; i < readynum; ++i)
            {
                int fd = eventArray[i].data.fd;
                
                // 此时有新连接过来
                if(fd == listen_fd)
                {
                    struct sockaddr_in clientaddr;
                    socklen_t len = sizeof(clientaddr);
                    int net_fd = accept(listen_fd, (struct sockaddr*)&clientaddr, &len);
                    if(net_fd < 0)
                    {
                        perror("net_fd");
                        continue;
                    }
                    // 打印连接的信息
                    printf("con %d tcp [%s:%d --> %s:%d] has connected.\n",
                           net_fd,
                           inet_ntoa(serveraddr.sin_addr),
                           ntohs(serveraddr.sin_port),
                           inet_ntoa(clientaddr.sin_addr),
                           ntohs(clientaddr.sin_port));
                    // 并将其添加到监听的红黑树上
                    event.data.fd = net_fd;
                    event.events = EPOLLIN;
                    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, net_fd, &event);


                }
                else 
                {
                    // 处理已经建立好的连接之间的通信
                    char buf[128] = {0};
                    ret = recv(fd, buf, sizeof(buf) - 1, 0); // 直接读取数据
                    if(ret <= 0)
                    {
                        if(ret == 0)
                        {
                            printf("client %d 主动断开连接\n", fd);
                        }
                        else 
                            perror("recv");

                        // 连接已经断开,将其从红黑树上删除
                        epoll_ctl(epoll_fd, EPOLL_CTL_DEL, fd, nullptr);
                        close(fd);
                        printf("client %d has closed\n", fd);
                        continue;
                    }
                    else 
                    {
                        // 收发信息并打印
                        printf("server recv %d bytes: %s\n", ret, buf);
                        ret = send(fd, buf, strlen(buf), 0);
                        printf("client recv %d bytes\n", ret);
                    }
                }
            }
        }
    }
    


    return 0;
}
