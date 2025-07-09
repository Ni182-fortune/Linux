#ifndef _TASK_H_
#define _TASK_H_

class Task
{
public:
	Task();
	virtual ~Task();
	
	// 执行任务的纯虚函数
	virtual void process() = 0;
};


#endif
