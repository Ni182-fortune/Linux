#include "ThreadPool.hpp"
#include "WorkerThread.hpp"

#include <unistd.h>
#include <stdio.h>

namespace wd
{

ThreadPool::ThreadPool(int threadNum, int queSize)
:_threads()
,_threadNum(threadNum)
,_queSize(queSize)
,_taskque(_queSize)
,_isExit(false)
{
    // 提前准备好空间,size() = 0
    _threads.reserve(_threadNum);
}

void ThreadPool::start()
{
    for(int i = 0; i < _threadNum; ++i)
    {
        // 创建N个子线程对象WorkerThread
        unique_ptr<Thread> up(new WorkerThread(*this));
        // 存入vector中,但up是一个左值,必须要转换成右值才能存入到容器中,
        // unique_ptr没有拷贝构造函数和赋值运算符函数
        _threads.push_back(std::move(up));
    }
    
    // 让每一个子线程运行起来
    for(auto &pthread : _threads)
    {
        pthread->start();
    }
}

// 停止线程池的运行
void ThreadPool::stop()
{
    // 当任务队列中还有任务时,暂时不退出,等待任务执行完毕
    while(!_taskque.empty())
    {
        sleep(1);
    }

    // 修改退出的标志位
    _isExit = true;

    // 通知所有线程醒来
    _taskque.wakeup();
    
    printf("\n threadpool is starting join sub threads \n");
    // 回收每一个子线程
    for(auto &pthread: _threads)
    {
        pthread->join();
    }

}

void ThreadPool::addTask(Task *task)
{
    if(task)
    {
        _taskque.push(task);
    }
}

void ThreadPool::doTask()
{
    // 当子线程退出while循环时,子线程就会结束运行
    while(!_isExit)
    {
        // 每一个子线程都要从任务队列中获取任务,并执行
        Task *ptask = _taskque.pop();
        if(ptask)
        {
            // 执行任务
            ptask->process();
        }

    }
}

} // end of namespace wd
