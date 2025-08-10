#include "Eventfd.hpp"

#include <my_header.h>
#include <sys/eventfd.h>
#include <poll.h>
#include <errno.h>
#include <unistd.h>
#include <iostream>

using std::cout;
using std::endl;

namespace wd
{

Eventfd::Eventfd(EventCallback &&cb)
:_eventfd(createEventfd())
,_cb(std::move(cb))
,_isStarted(false)
{
    
}
    
Eventfd::~Eventfd()
{
    // 回收创建的fd
    close(_eventfd);
}
    
// 运行在子线程中
// 开始监听
void Eventfd::start()
{
    // 调用poll函数进行监听
    struct pollfd pfd;
    // 监听内核计数器值的变动
    pfd.fd = _eventfd;
    pfd.events = POLLIN; // 读事件监听
    
    // 事件循环进行监听
    // 利用标志位来控制循环
    _isStarted = true;
    while(_isStarted)
    {
        // 目前只有一个fd被监听
        int ready_num = poll(&pfd, 1, 6000);
        if(ready_num < 0 && errno == EINTR)
        {
            // 中断导致的
            continue; 
        }
        else if(ready_num < 0)
        {
            // 发生了错误
            perror("poll");
            return;
        }
        else if(ready_num == 0)
        {
            printf("poll timeout\n");
        }
        else
        {
            // ready_num > 0的情况
            handleReadEvent();
            if(_cb)
            {
                _cb(); // 执行任务
            }
        }
    }
    
}

    
// 在不同的线程间进行通知
// 在主线程中进行通知操作
void Eventfd::notify()
{
    // 设置通知的数字为1
    uint64_t one = 1;
    int ret = write(_eventfd, &one, sizeof(one));
    // 如果内核缓冲区返回的计数值不是8字节说明出问题了
    if(ret != sizeof(one))
    {
        perror("write");
    }
}


// 
void Eventfd::stop()
{
    _isStarted = false;
}
    
// 创建进程间通信的实例fd
int Eventfd::createEventfd()
{
    int fd = eventfd(0, 0); // initVal和flag
    if(fd < 0)
    {
        perror("eventfd");
    }
    return fd;
}
    
// 当内核计数器发生变动时需要处理读消息事件
// 执行时会将内核计数器计数清零
void Eventfd::handleReadEvent()
{
    uint64_t core_Nownum = 0;
    int ret = read(_eventfd, &core_Nownum, sizeof(core_Nownum));
    printf("core_NewNum = %ld \n", core_Nownum);
    // 内核缓冲区返回的值必须是8字节
    if(ret != sizeof(core_Nownum))
    {
        perror("read");
    }
}

} // end of namespace wd
