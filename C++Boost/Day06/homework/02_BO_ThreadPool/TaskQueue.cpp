#include "TaskQueue.h"

TaskQueue::TaskQueue(size_t capa)
:_capacity(capa)
,_que()
,_mutex()
,_notEmpty()
,_notFull()
,_flag(true)
{
	
}

TaskQueue::~TaskQueue()
{
	
}
	
// 生产数据与消费数据
void TaskQueue::push(ElemType &&taskcb)
{
	// 1.先上锁
	unique_lock<mutex> ul(_mutex);
	// 2.判满
	while(full()) // 为了解决虚假唤醒的问题将if改为while循环
	{
		// 2.1若仓库满,则睡觉
		_notFull.wait(ul);
	}
	// 2.2若仓库不满,将数据存放到仓库queue中
	_que.push(taskcb);
	// 3.唤醒消费者
	_notEmpty.notify_one();
	
}

ElemType TaskQueue::pop()
{
	// 1.上锁
	unique_lock<mutex> ul(_mutex);
	// 2.判空 + 标志位flag判断线程是否空闲
	while(empty() && _flag)
	{
		// 2.1若仓库空,则睡觉
		_notEmpty.wait(ul);
	}
	if(_flag)
	{
		// 2.2若仓库不空,将数据从仓库queue中取出
		ElemType temp = _que.front();
		_que.pop(); // 然后删除
		// 3.唤醒生产者
		_notFull.notify_one();
		return temp;
	}
	else 
	{
		// 仓库为空
		return nullptr;
	}
	
	
}
	
// 判空与判满
bool TaskQueue::empty () const
{
	return _que.size() == 0;
}
bool TaskQueue::full ()const
{
	return _que.size() == _capacity;
}
	
// 唤醒所有在_notEmpty条件变量上的线程
void TaskQueue::wakeup()
{
	_flag = false;
	_notEmpty.notify_all();
}
