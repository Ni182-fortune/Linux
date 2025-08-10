#include "EventLoop.hpp"
#include "Acceptor.hpp"
#include "TcpConnection.hpp"

#include <sys/epoll.h>
#include <errno.h>

namespace wd
{

EventLoop::EventLoop(Acceptor &acceptor)
:_epfd(createEpollFd())
,_eventfd(createEventfd())
,_acceptor(acceptor)
,_isLooping(false)
,_eventArr(1000) // 预留1000个就绪的事件空间
{
    // 创建完事件循环后立刻监听fd
    addEpollReadEvent(_acceptor.fd());
    // 用epoll对内核计数器进行监听
    addEpollReadEvent(_eventfd);
}
    
EventLoop::~EventLoop()
{
    close(_epfd);
    close(_eventfd);
}

// 用loop封装整个事件循环的执行
void EventLoop::loop()
{
    _isLooping = true;
    while(_isLooping)
    {
        waitEpollFd();
    }
}

// 要与loop函数运行在不同的线程
void EventLoop::unloop()
{
    _isLooping = false;
}

// 把注册的函数对象转交给runInLoop函数
void EventLoop::runInLoop(Functor &&cb)
{
    // 临界资源, 多线程环境下要加锁
    {
        MutexLockGuard autolock(_mutex);
        // 先将cb打包放到pendingFunctors里面
        _pengdingFunctors.push_back(cb);
    }

    // 通知IO线程发送数据
    notify();

}


// waitEpollFd是对loop内部循环体的封装
void EventLoop::waitEpollFd()
{
    // 内部调用epoll_wait
    int ready_num = epoll_wait(_epfd, _eventArr.data(), _eventArr.size(), 5000);
    if(ready_num == -1 && errno == EINTR)
    {
        // 出现中断错误直接返回
        return;
    }
    else if(ready_num == -1)
    {
        perror("epoll_wait");
        exit(EXIT_FAILURE);
    }
    else if(ready_num == 0)
    {
        // 没有监听到就绪的fd就打印超时信息
        printf("epoll timeout\n");
    }
    else
    {
        // ready_num > 0
        for(int i = 0; i < ready_num; ++i)
        {
            // 处理连接,先从事件数组中获取就绪的fd
            int fd = _eventArr[i].data.fd;
            if(fd == _acceptor.fd())
            {
                // 有新连接过来了需要处理
                handleNewConnection();
            }
            // 内核计数器计数值发生改变
            else if(fd == _eventfd)
            {
                // 处理读事件
                handleReadEvent();
                // 执行已经注册过的函数对象
                doPendingFunctors();
            }
            else 
            {
                // 处理已经建立好的fd的通信
                handleMessage(fd);
            }
        }
    }
}
    
// 回调函数的调用时机
// waitEpollFd内部要处理1.新连接
void EventLoop::handleNewConnection()
{
    // 获取新连接
    int net_fd = _acceptor.accept();
    // 添加epoll对net_fd的监听
    addEpollReadEvent(net_fd);

    // 创建TcpConnection对象, this指针代表EventLoop对象
    TcpConnectionPtr Tcp_conn(new TcpConnection(net_fd, this));
    // 设置三个函数对象用于...
    // 由于handleNewConnection函数并没有进行传参,
    // 要想把这三个函数设置过去,只能将它们设置为EventLoop的数据成员
    // 然而TcpConnection的TcpConnectionCallback函数要求的是传右值
    Tcp_conn->setAllCallbacks(std::move(_onConnection), 
                              std::move(_onMessage),
                              std::move(_onClose));

    // 添加到_conns_map中
    _conns_map.insert(std::make_pair(net_fd, Tcp_conn));

    // 调用连接建立时的回调函数(函数对象)
    Tcp_conn->handleNewConnectionCallback();

}
    
// waitEpollFd对已经建立好的连接的处理
void EventLoop::handleMessage(int fd)
{
    // 先通过fd查找到TcpConnection对象
    auto it = _conns_map.find(fd);
    if(it != _conns_map.end())
    {
        // 找到TcpConnection对象后再判断连接是否断开了
        bool isClosed = it->second->isClosed();
        if(isClosed)
        {
            // 连接断开的情况,调用断开处理的函数对象
            it->second->handleCloseCallback();
            // 从epoll的监听红黑树上删除
            delEpollReadEvent(fd);
            // 从_conns_map中删除
            _conns_map.erase(fd);
        }
        else
        {
            // 连接没有断开的情况,发送消息,调用消息到达时的对象
            it->second->handleMessageCallback();
            
        }
    }
}

// 创建epoll_create1的实例fd
int EventLoop::createEpollFd()
{
    int fd = epoll_create1(0);
    if(_epfd < 0)
    {
        perror("epoll_create1");
    }
    return fd;
}
    
// 添加要监听的读事件
void EventLoop::addEpollReadEvent(int fd)
{
    struct epoll_event event;
    memset(&event, 0, sizeof(event));
    event.data.fd = fd;
    event.events = EPOLLIN; // 读事件的监听
    int ret = epoll_ctl(_epfd, EPOLL_CTL_ADD, fd, &event);
    if(ret < 0)
    {
        perror("epoll_ctl");
    }

}   

    
// 从监听的读事件中删除
void EventLoop::delEpollReadEvent(int fd)
{
    struct epoll_event event;
    memset(&event, 0, sizeof(event));
    event.data.fd = fd;
    int ret = epoll_ctl(_epfd, EPOLL_CTL_DEL, fd, &event);
    if(ret < 0)
    {
        perror("epoll_ctl");
    }
    
}
    
// 创建eventfd
int EventLoop::createEventfd()
{
    int fd = eventfd(0, 0);
    if(fd < 0)
    {
        perror("eventfd"); 
    }
    return fd;
}
    
// 处理poll的读事件
void EventLoop::handleReadEvent()
{
    uint64_t core_Nownum = 0;
    int ret = read(_eventfd, &core_Nownum, sizeof(core_Nownum));
    if(ret != sizeof(core_Nownum))
    {
        perror("read");
    }

}
    
// 使内核计数器计数值发生改变来通知读事件
void EventLoop::notify()
{
    uint64_t one = 1;
    int ret = write(_eventfd, &one, sizeof(one));
    if(ret != sizeof(one))
    {
        perror("write");
    }
}

void EventLoop::doPendingFunctors()
{
    printf(">>doPendingFunctors\n");
    // 为了防止访问_pendingFunctors会被阻塞,
    // 先用一个临时的vector存放,释放对_pendingFunctors的锁
    vector<Functor> temp;

    // 接下来遍历pendingfunctors,执行每一个函数对象
    // 由于_pendingFunctors是临界资源,访问时需要进行加锁
    // 此处使用语句块,减小加锁的范围
    {
        MutexLockGuard autolock(_mutex);
        // 经过交换以后,_pengdingFunctors被解放出来了,
        // 其他的计算线程可以对它进行修改操作
        temp.swap(_pengdingFunctors);
    }

    for(auto &f: temp)
    {
        // 执行回调函数
        f();
    }
    

}   

} // end of namespace wd
