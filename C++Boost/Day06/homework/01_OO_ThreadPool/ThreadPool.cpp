#include "ThreadPool.h"
#include "Task.h"

#include <thread>
#include <iostream>
#include <chrono>

using std::cout;
using std::endl; 

ThreadPool::ThreadPool(size_t threadNum, size_t capa)
:_threadNum(threadNum)
,_threads()
,_capacity(capa)
,_taskQue(_capacity)
,_isExit(false)
{
	
}

ThreadPool::~ThreadPool()
{
	
}
	
// 线程池的启动
void ThreadPool::start()
{
	// 子线程的创建与启动操作,同时还要存放在vector中
	for(size_t idx = 0; idx < _threadNum; ++idx)
	{
		thread th(&ThreadPool::doTask, this);
		// 此处往vector里面存右值引用的原因是
		// vector里面存的是一个个线程,而线程的拷贝构造函数已经被删除了,
		// 只能使用移动构造函数进行拷贝到vector中
		_threads.push_back(std::move(th));
	}
	
}

// 线程池的停止
void ThreadPool::stop()
{
	// 只要任务队列不为空,那么主线程得等子线程
	while(!_taskQue.empty())
	{
		// 让主线程放弃对CPU的控制权, 防止CPU空转
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}
	
	// 所有线程均执行完毕, 可以将退出标志位设为true
	_isExit = true;
	
	// 唤醒所有可能在_notEmpty条件变量上睡眠的线程
	_taskQue.wakeup();
	
	// 回收线程对象
	for(auto &th : _threads)
	{
		// 让其他线程等着子线程的执行,子线程运行结束后就相当于stop了
		th.join();
	}
	
}

// 添加任务
void ThreadPool::addTask(Task * ptask)
{
	if(ptask)
	{
		_taskQue.push(ptask);
	}
}

// 获取任务
Task *ThreadPool::getTask()
{
	return _taskQue.pop();
}

// 子线程执行任务
void ThreadPool::doTask()
{
	while(!_isExit)
	{
		// 获取任务并执行任务
		Task *ptask = getTask();
		if(ptask)
		{
			// 执行任务必然会走多态
			ptask->process();
		}
		else
		{
			cout << "ptask == nullptr" << endl;
		}
	}
}
