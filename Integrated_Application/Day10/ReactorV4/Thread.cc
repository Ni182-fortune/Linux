#include "Thread.hpp"

#include <stdio.h>
#include <string.h>

namespace wd
{

// 参数为右值引用,表示要绑定右值
Thread::Thread(ThreadCallback &&cb)
:_pthid(0)
,_isRunning(false)
,_cb(std::move(cb))
{
}

// 启动一个子线程   
void Thread::start()
{
    if(!_isRunning)
    {
        int ret = pthread_create(&_pthid, nullptr, start_routine, this);
        
        if(ret != 0)
        {
            fprintf(stderr, "%s", strerror(ret));
            return;
        }
        
        _isRunning = true;
    }
}
    
// 等待子线程运行结束
void Thread::join()
{
    if(_isRunning)
    {
        pthread_join(_pthid, nullptr);
        _isRunning = false;
    }

}

// 子线程入口函数
void *Thread::start_routine(void *arg)
{
    Thread *pthread = static_cast<Thread*>(arg);
    if(pthread)
    {
        pthread->_cb();
    }

    return nullptr;
}

};
