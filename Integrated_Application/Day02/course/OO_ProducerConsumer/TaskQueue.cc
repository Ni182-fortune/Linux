#include "TaskQueue.hpp"
#include "MutexLock.hpp"

#include <iostream>
using std::cout;
using std::endl;

namespace wd
{
    
TaskQueue::TaskQueue(int queSize)
:_que()
,_queSize(queSize)
,_mutexObj()
,_notFull(_mutexObj)
,_notEmpty(_mutexObj)
{

}

bool TaskQueue::empty()
{
    return _que.size() == 0;
}

bool TaskQueue::full()
{
    return _que.size() == _queSize;
}

// push是运行在生产者的线程
void TaskQueue::push(int value)
{
    MutexLockGuard autolock(_mutexObj);
    // 先判断队列是否为满
    while(full())
    {
        // 满则等待
        _notFull.wait();
    }

    // 不满则放入
    _que.push(value);

    // 通知消费者线程取走数据
    _notEmpty.notifyOne();
}

// pop是运行在消费者的线程
int TaskQueue::pop()
{
    // 先判断队列是否为空
    while(empty())
    {   
        // 空则等待
        _notEmpty.wait();
    }

    // 不空则消费
    int temp = _que.front();
    _que.pop();

    // 通知生产者线程生产数据
    _notFull.notifyOne();
    return temp;
}

} // end of namespace wd
