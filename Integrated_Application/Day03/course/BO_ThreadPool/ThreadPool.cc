#include "ThreadPool.hpp"

#include <stdio.h>
#include <unistd.h>

namespace wd
{

ThreadPool::ThreadPool(int threadNum, int queSize)
:_threads()
,_threadNum(threadNum)
,_queSize(queSize)
,_taskque(_queSize)
,_isExit(false)
{
    // 提前预留vector的空间
    _threads.reserve(_threadNum);
}

// 开启线程池的运行
void ThreadPool::start()
{
    for(int i = 0; i < _threadNum; ++i)
    {
        unique_ptr<Thread> up(new Thread(std::bind(&ThreadPool::doTask, this)));
        _threads.push_back(std::move(up));
    }

    for(auto &pthread: _threads)
    {
        pthread->start();
    }

}
// 停止线程池的运行
void ThreadPool::stop()
{
    //当任务队列中还有任务时，暂时不退出，等待任务执行完毕
    while(!_taskque.empty())
    {
        sleep(1);
    }

    // 修改退出的标志位
    _isExit = true;

    // 通知所有子线程从wait中醒来
    _taskque.wakeup();

    printf("\n threadpool is starting join sub threads\n");
    // 回收每一个子线程
    for(auto &pthread: _threads)
    {
        pthread->join();
    }

}

// 增加任务
void ThreadPool::addTask(Task &&cb)
{
    if(cb)
    {
        _taskque.push(std::move(cb));
    }
}

// 每一个子线程都要做的事
void ThreadPool::doTask()
{
    while(!_isExit)
    {
        Task task = _taskque.pop();
        if(task)
        {
            // 执行任务
            task();
        }
    }
}

} // end of namespace wd
