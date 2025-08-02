#include <my_header.h>
#include <sys/types.h>
#include <asm-generic/socket.h>
#include <sys/epoll.h>
#include <cstdlib>
#include <cerrno>

#define MAX_EVENTARRAY_SIZE 100
#define EPOLL_TIMEOUT 5000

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

    // 4.创建epoll的实例,也是一个文件描述符
    int epoll_fd = epoll_create1(0);
    if(epoll_fd < 0)
    {
        perror("epoll_create1");
        close(listen_fd);
        return EXIT_FAILURE;
    }
    printf(">> epoll_fd: %d\n", epoll_fd);

    // 5.epoll添加对listen_fd事件的监听
    // 创建epoll_struct结构体
    struct epoll_event event;
    // 清空一下event,防止有脏数据
    memset(&event, 0, sizeof(event));
    // 进行注册，待监听的事件和事件的类型
    event.data.fd = listen_fd;
    event.events = EPOLLIN; // 对listen_fd上的读事件进行监听
    int ret3 = epoll_ctl(epoll_fd, EPOLL_CTL_ADD, listen_fd, &event);
    if(ret3 < 0)
    {
        perror("epoll_ctl");
        close(listen_fd);
        close(epoll_fd);
        return EXIT_FAILURE;
    }

    // 6.事件循环,不断的对事件进行监听
    // 6.1创建用户态的数组拷贝内核态的就绪链表中就绪的fd
    struct epoll_event eventArray[MAX_EVENTARRAY_SIZE] = {0};
    while(1)
    {
        // 已就绪的文件描述符数量,epoll_wait不断检测红黑树上是否有已经就绪的fd
        int readynum = epoll_wait(epoll_fd, eventArray, MAX_EVENTARRAY_SIZE, EPOLL_TIMEOUT);
        if(readynum == -1 && errno == EINTR) // 中断错误
        {
            //被信号影响
            continue;
        } 
        else if(readynum == -1)
        {
            perror("epoll_wait");
        }
        // 这种写法不容易出错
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

                // listen_fd的值为3
                // 标准输入标准输出和标准错误占0~2
                if(fd == listen_fd)
                {
                    // 6.1有新连接过来
                    // 存储新连接的客户端的网络地址信息
                    struct sockaddr_in clientaddr;
                    // 告诉accept函数客户端地址结构体的长度
                    socklen_t len = sizeof(clientaddr);
                    // net_fd = 4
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
                else // 非listen_fd
                {
                    // net_fd已经建立好的连接上有读事件就绪
                    char buf[128] = {0};
                    // 6.4接收数据
                    int ret4 = recv(fd, buf, sizeof(buf), 0);
#if 1 // 没有对客户端断开的情况做处理的话,会一直打印空串
                    if(0 == ret4)
                    {
                        // 6.6表示连接已经断开了
                        event.data.fd = fd;
                        // 并将其从epoll监听的红黑树上删除
                        epoll_ctl(epoll_fd, EPOLL_CTL_DEL, fd, &event);
                        close(fd); 

                        printf("connect %d has closed\n", fd);
                        // 不再继续往下走了,选择使用continue
                        continue;
                    }
#endif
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

