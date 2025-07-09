#include "Task.h"
#include "ThreadPool.h"

#include <stdlib.h>
#include <time.h>
#include <iostream>
#include <memory>

using std::cout;
using std::endl;
using std::unique_ptr;

class MyTask
:public Task
{
public:
	virtual void process() override
	{
		::srand(::clock());
		int num = ::rand() % 100;
		cout << ">>MyTask process num = " << num << endl;
	}
	
};

void test()
{
	unique_ptr<Task> ptask(new MyTask());
	
	// 创建线程池对象
	ThreadPool pool(4, 10);
	// 启动线程池(启动子线程)
	pool.start();

	// 添加任务
	int count = 20;
	while(count--)
	{
		pool.addTask(ptask.get());
		cout << "count = " << count << endl;
	}
	
	pool.stop();
}

int main(int argc, char *argv[])
{
	test();
	return 0;
}
