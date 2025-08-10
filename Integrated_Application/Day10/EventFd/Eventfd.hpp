#ifndef __Eventfd_H_ 
#define __Eventfd_H_

#include <functional>

namespace wd
{
// 给回调函数取个别名
using EventCallback = std::function<void()>;

class Eventfd
{
public:
    Eventfd(EventCallback &&cb);
    ~Eventfd();

    // 线程开始
    void start();

    // 在不同的线程间进行通知
    void notify();

    // 线程结束
    void stop();

private:
    // 创建进程间通信的实例fd
    int createEventfd();
    // 当内核计数器发生变动时需要处理读消息事件
    void handleReadEvent();

private:
    int _eventfd;
    // 设置回调函数,通知后需要去执行的任务
    EventCallback _cb;
    // 用于判断线程是否运行的标志位
    bool _isStarted;
};



} // end of namespace wd

#endif

