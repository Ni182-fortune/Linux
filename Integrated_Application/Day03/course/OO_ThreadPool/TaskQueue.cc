#include "TaskQueue.hpp"
#include "MutexLock.hpp"
#include "Condition.hpp"

namespace wd
{

TaskQueue::TaskQueue(int queSize)
:_que()
,_queSize(queSize)
,_mutexObj()
,_notFull(_mutexObj)
,_notEmpty(_mutexObj)
,_flag(true)
{

}

bool TaskQueue::empty() const
{
    return _que.size() == 0;
}

bool TaskQueue::full() const
{
    return _que.size() == _queSize;
}

void TaskQueue::push(ElemType task)
{
    MutexLockGuard autolock(_mutexObj);
    while(full())
    {
        _notFull.wait();
    }

    _que.push(task);
    
    // 通知消费者线程取数据
    _notEmpty.notifyOne();

}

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
        // 通知生产者线程生产数据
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

