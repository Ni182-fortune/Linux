#include "TaskQueue.hpp"

#include <unistd.h>
#include <stdio.h>

namespace wd
{
TaskQueue::TaskQueue(int queSize)
:_que()
,_queSize(queSize)
,_mutexObj()
,_notFull(_mutexObj)
,_notEmpty(_mutexObj)
,_flag(true)
{}

bool TaskQueue::empty() const
{
    return _que.size() == 0;
}
    
bool TaskQueue::full() const
{
    return _que.size() == _queSize;
}
  
// push是运行着的生产者进程
void TaskQueue::push(ElemType e)
{
    // 互斥访问任务队列这个临界资源
    MutexLockGuard autolock(_mutexObj);
    // 任务队列已满时,需要等待
    while(full())
    {
        _notFull.wait();
    }

    _que.push(e);

    // 通知消费者线程获取数据
    _notEmpty.notifyOne();
}

// pop是运行在消费者线程
ElemType TaskQueue::pop()
{
    ElemType temp;
    MutexLockGuard autolock(_mutexObj);
    while(_flag && empty())
    {
        _notEmpty.wait();
    }

    if(_flag)
    {
        temp = _que.front();
        _que.pop();
        // 通知生产者生产数据
        _notFull.notifyOne();
    }
    else
    {
        temp = nullptr;
    }
    
    return temp;

}

void TaskQueue::wakeup()
{
    _flag = false;
    _notEmpty.notifyAll();
}




} // end of namespace wd

