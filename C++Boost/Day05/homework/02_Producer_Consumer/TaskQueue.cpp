#include "TaskQueue.h"

using std::unique_lock;

class TaskQueue; // 前向声明

TaskQueue::TaskQueue(size_t capacity)
:_capacity(capacity)
,_que()
,_mutex()
,_notEmpty()
,_notFull()
{

}

TaskQueue::~TaskQueue()
{

}

void TaskQueue::push(const int &value)
{
    // 1.先上锁
    unique_lock<mutex> ul(_mutex);
    // 2.再判断queue是否为满,为了防止被系统意外唤醒(虚假唤醒),需要使用while循环进行循环判断
    while(full())
    {
        // 2.1若为满,则睡觉
        //wait函数的底层会：先解锁（释放锁），然后睡眠
        //在被唤醒之后，要：先抢锁、最后返回(抢到才能返回)
        _notFull.wait(ul);
    }
    // 2.2若不满,则进行push操作
    _que.push(value);
    // 3.唤醒消费者线程
    _notEmpty.notify_one();
    // -1.解锁


}

int TaskQueue::pop()
{
    // 1.先上锁
    unique_lock<mutex> ul(_mutex);
    // 2.再判断queue是否为空
    while(empty())
    {
        // 2.1若为空,则睡觉
        _notEmpty.wait(ul);
    }
    // 2.2若不为空则执行pop操作
    int temp = _que.front();
    _que.pop();
    // 3.唤醒生产者线程
    _notFull.notify_one();
    return temp;
    // -1.解锁
}

bool TaskQueue::empty()
{
    return _que.size() == 0;
}

bool TaskQueue::full()
{
    return _que.size() == _capacity;
}

