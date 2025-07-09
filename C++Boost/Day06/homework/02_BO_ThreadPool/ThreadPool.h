#ifndef _THREADPOOL_H_
#define _THREADPOOL_H_

#include "TaskQueue.h"
#include <vector>
#include <thread>
#include <functional>

using std::vector;
using std::thread;
using std::function;

using Task = function<void()>;

class ThreadPool
{
public:
	ThreadPool(size_t threadNum, size_t capa);
	~ThreadPool();
	
	// 线程池的启动与停止
	void start();
	void stop();
	
	// 添加任务与获取任务
	void addTask(Task &&task);
	Task getTask();
	
	// 线程池交给子线程的任务
	void doTask();
	
private:
	// 子线程的数目
	size_t _threadNum;
	
	// 存放线程的容器
	vector<thread> _threads;
	
	// 任务队列的大小
	size_t _capacity;
	
	// TaskQueue作为ThreadPool的子对象
	TaskQueue _taskQue;

	// 标识线程池是否退出的标志位
	bool _isExit;
	
};

#endif 
