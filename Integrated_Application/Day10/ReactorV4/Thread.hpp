#ifndef __Thread_H_
#define __Thread_H_

#include "Noncopyable.hpp"
#include <pthread.h>

#include <functional>

namespace wd
{
using ThreadCallback = std::function<void()>;

// 具体类
class Thread
    :private Noncopyable
{
public:
    // 参数为右值引用,表示要绑定右值
    Thread(ThreadCallback &&cb);
    ~Thread() {}

    // 启动一个子线程
    void start();
    // 等待子线程运行结束
    void join();

private:
    // 子线程入口函数
    static void *start_routine(void *);

private:
    // 线程id
    pthread_t _pthid;
    // 判断线程状态是否在运行
    bool _isRunning;
    ThreadCallback _cb;
};

} // end of namespace wd


#endif

