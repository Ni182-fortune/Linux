#ifndef __WorkerThread_H_
#define __WorkerThread_H_

#include "Thread.hpp"
#include "ThreadPool.hpp"

namespace wd
{

class WorkerThread
    :public Thread
{
public:
    WorkerThread(ThreadPool & pool)
    :_threadpool(pool)
    {}
    
private:
    void run() override
    {
        _threadpool.doTask();
    }

private:
    ThreadPool &_threadpool;
};



} // end of namespace wd

#endif

