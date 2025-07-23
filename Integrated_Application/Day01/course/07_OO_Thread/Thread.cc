#include <stdio.h>
#include <string.h>

#include "Thread.hpp"

namespace wd
{
Thread::Thread()
    :_pthid(0)
    ,_isRunning(false)
    {
        
    }

void Thread::start() 
{
    // 若没有启动则进行子线程的创建
    if(!_isRunning)
    {
        int ret = pthread_create(&_pthid,
                                 nullptr,
                                 start_routine,
                                 this);
        if(ret != 0)
        {
            fprintf(stderr, "%s", strerror(ret));
            return;
        }
        _isRunning = true;
    }
}

void *Thread::start_routine(void *arg)
{
    // 在线程入口函数内部必须要调用run方法
    // 其代表线程要执行的任务
    Thread *pthread = static_cast<Thread*>(arg);
    if(pthread)
    {
        // 基类指针调用纯虚函数
        pthread->run();
    }

    return nullptr;
}

void Thread::join()
{
    if(_isRunning)
    {
        pthread_join(_pthid, nullptr);
        _isRunning = false;
    }
}

} // end of namespace wd






