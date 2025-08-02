#include "Thread.hpp"

#include <stdio.h>
#include <string.h>

namespace wd
{

Thread::Thread()
:_pthid(0)
,_isRunning(false)
{
}
    
// 启动一个子线程
void Thread::start()
{
    // 若线程没有启动则进行线程创建
    if(!_isRunning)
    {
        // 线程入口函数传参this指针的原因是
        // 派生类需要在run方法里面调用push和pop函数
        int ret = pthread_create(&_pthid, NULL, start_routine, this);
        if(ret != 0)
        {
            //进行错误处理
            fprintf(stderr, "%s", strerror(ret));
            return;
        }
        _isRunning = true;
    }
}

// 等待一个子线程运行结束
void Thread::join()
{
    if(_isRunning)
    {
        pthread_join(_pthid, nullptr);
    }

    // 线程结束后修改其运行状态为false
    _isRunning = false;
}

void *Thread::start_routine(void *arg)
{
    // 在线程入口函数内部必须调用run方法
    // run方法是线程要执行的任务
    Thread *pthread = static_cast<Thread *>(arg);
    // 若pthread不为空说明获取到了this指针
    if(pthread)
    {
        // 基类指针指向派生类函数
        pthread->run();
    }

    return nullptr;
}

}// end of namespace wd
 
