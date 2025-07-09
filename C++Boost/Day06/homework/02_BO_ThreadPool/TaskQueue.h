#ifndef _TASKQUEUE_H_
#define _TASKQUEUE_H_

#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>

using std::queue;
using std::mutex;
using std::condition_variable;
using std::unique_lock;
using std::function;

using ElemType = function<void()>;


class TaskQueue
{
public:
	TaskQueue(size_t capa);
	~TaskQueue();
	
	// 生产数据与消费数据
	void push(ElemType &&taskcb);
	ElemType pop();
	
	// 判空与判满
	bool empty() const;
	bool full() const;
	
	// 唤醒所有在_notEmpty条件变量上的线程
	void wakeup();
	
private:
	// 任务队列(仓库)的大小
	size_t _capacity;
	
	// 存放数据的queue
	queue<ElemType> _que;
	
	// 互斥访问共享资源
	mutex _mutex;
	
	// 非空条件变量
	condition_variable _notEmpty;
	// 非满条件变量
	condition_variable _notFull;
	
	// 让线程池中的线程退出的标志位
	bool _flag;
	
};


#endif
