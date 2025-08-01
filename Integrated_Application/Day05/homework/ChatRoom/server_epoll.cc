#include <my_header.h>
#include <errno.h>
#include <map>
#include <set>
#include <sys/epoll.h>
#include <sys/socket.h>

#define MAX_EVENTARRAY_SIZE 100
#define EPOLL_TIMEOUT 1000

using std::map;
using std::set;

int main()
{
    // 1. 创建监听的套接字
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(listen_fd < 0)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    // 1.2设置套接字属性,网络地址可以重用
    int on = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on));
    // 2.1配置网络地址
    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // 2.2绑定网络地址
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
    if(epoll_fd < 0)
    {
        perror("epoll_create1");
        close(listen_fd);
        return EXIT_FAILURE;
    }

    // 5.epoll添加对listen_fd事件的监听
    // 5.1先创建event事件
    struct epoll_event event;
    memset(&event, 0, sizeof(event));
    // 5.2对listen_fd进行监听
    event.data.fd = listen_fd;
    event.events = EPOLLIN; //对其读事件进行监听
    // 5.3将监听的事件添加到红黑树上
    ret = epoll_ctl(epoll_fd, EPOLL_CTL_ADD, listen_fd, &event);
    if(ret < 0)
    {
        perror("epoll_ctl");
        close(listen_fd);
        close(epoll_fd);
        return EXIT_FAILURE;
    }

    // 保存已经建立好连接的fd和上一次发送数据的时间
    map<int, int> conns_map;

    // 6. 事件循环,不断的对事件进行监听
    // 6.1先创建用户态的事件数组保存内核态中就绪信息
    struct epoll_event eventArray[MAX_EVENTARRAY_SIZE] = {0};
    // 6.2通过循环对事件进行监听
    while(1)
    {
        /* printf("\nbefore epoll_wait\n"); */
        int readynum = epoll_wait(epoll_fd, eventArray, MAX_EVENTARRAY_SIZE, EPOLL_TIMEOUT);
        if(readynum == -1 && errno == EINTR)
        {
            // 被中断信打断正常执行,重新监听
            continue;
        }
        else if(readynum == -1)
        {
            // 此时出现了错误
            perror("epoll_wait");
        }
        else if(0 == readynum)
        {
            // 没有任何文件描述符准备就绪
            printf("epoll timeout\n");
        }
        else 
        {
            // readynum > 1的情况
            /* printf(">> readynum = %d\n", readynum); */
            //有fd就绪的情况下,从就绪数组中获取fd
            for(int i = 0; i < readynum; ++i)
            {
                int fd = eventArray[i].data.fd;
                if(fd == listen_fd)
                {
                    // 7.1表示有新连接过来了,需要进行处理
                    struct sockaddr_in clientaddr;
                    socklen_t len = sizeof(clientaddr);
                    // 获取到用于通信的net_fd
                    int net_fd = accept(listen_fd, (struct sockaddr*)&clientaddr, &len);
                    if(net_fd < 0)
                    {
                        perror("accept");
                    }

                    // 7.2对新连接的信息进行打印
                    printf("conn %d tcp: [%s:%d --> %s:%d] has connected\n",
                           net_fd,
                           inet_ntoa(serveraddr.sin_addr),
                           ntohs(serveraddr.sin_port),
                           inet_ntoa(clientaddr.sin_addr),
                           ntohs(clientaddr.sin_port));

                    // 7.3 epoll对net_fd进行读事件的监听
                    event.data.fd = net_fd;
                    event.events = EPOLLIN;
                    // 并将其添加到红黑树中
                    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, net_fd, &event);
                    // 将其时间添加到conns_map中去,方便超时踢出
                    int initTime = time(nullptr);
                    conns_map[net_fd] = initTime;
                }
                else 
                {
                    // 此时fd已经建立好的连接上有读事件就绪
                    char buf[128] = {0};
                    /* printf("process recv operation\n"); */
                    // 8.1从内核缓冲区获取数据
                    ret = recv(fd, buf, sizeof(buf), 0);
                    if(0 == ret)
                    {
                        // 表示连接已经断开了,获取了fd后并将其从监听的红黑树上删除
                        event.data.fd = fd;
                        epoll_ctl(epoll_fd, EPOLL_CTL_DEL, fd, 0);
                        // 再将其从conns_map中删掉
                        conns_map.erase(fd);
                        close(fd);
                        printf("client %d has closed\n", fd);
                        continue; // 不再执行以下流程,继续监听就绪的fd
                    }
                    // ret > 0的情况
                    // 从buf中获取接收到的信息
                    printf("server recv from client %d: %s\n", fd, buf);
                    // 并更新发送这条消息的fd的时间
                    conns_map[fd] = time(nullptr);
                    // 然后执行转发操作
                    // 在转发前检查消息长度
                    if (ret > 0 && strlen(buf) > 0) {
                        for(auto & elem: conns_map) {
                            if(elem.first != fd) {
                                send(elem.first, buf, strlen(buf), 0);
                            }
                        }
                    }

                    /* for(auto & elem: conns_map) */
                    /* { */
                    /*     // 发送数据的客户端fd不需要接收自己的数据 */
                    /*     if(elem.first != fd) */
                    /*     { */
                    /*         send(elem.first, buf, strlen(buf), 0); */
                    /*     } */
                    /* } */
                }

            } // end of outer for
        } // end of outer else
        // 9.对超时断开连接的处理
        // 前面已经将所有就绪的fd处理完毕了,再进行超时断开连接
        // 记录现在的时间
        int currentTime = time(nullptr);
        set<int> deleFd_set;
        for(auto &elem: conns_map)
        {
            // 遍历conns_map
            if(currentTime - elem.second >= 30)
            {
                close(elem.first); // 关闭对应的fd
                printf("client %d has closed\n", elem.first);
                // 并将待删除的fd放入deleFd_set中
                // 以免conns_map出现迭代器失效的问题
                deleFd_set.insert(elem.first);
            }
        }
        // 将deleFd_set中保存的超时踢出的fd从conns_map中统一删除
        for(auto &fd: deleFd_set)
        {
            conns_map.erase(fd);
        }
        /* printf("\n after process timeout fds.\n"); */

    } // end of while(1)

    close(listen_fd);
    close(epoll_fd);
    return 0;

}
