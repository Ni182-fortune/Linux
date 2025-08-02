#ifndef _Thread_H_
#define _Thread_H_

#include "Noncopyable.hpp"
#include <pthread.h>

namespace wd
{

class Thread
    :private Noncopyable
{
public:
    Thread();
    virtual ~Thread(){}
    
    // 启动一个子线程
    void start();

    // 等待一个子线程运行结束
    void join();

private:
    virtual void run() = 0;

    // 子线程入口函数
    static void *start_routine(void *);

private:
    // 线程id
    pthread_t _pthid;
    // 判断线程运行情况
    bool _isRunning;



};


} // end of namespace wd


#endif

