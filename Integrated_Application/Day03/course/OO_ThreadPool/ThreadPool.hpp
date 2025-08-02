#ifndef __ThreadPool_H_
#define __ThreadPool_H_

#include "Task.hpp"
#include "TaskQueue.hpp"
#include "Thread.hpp"

#include <vector>
#include <memory>

using std::vector;
using std::unique_ptr;

namespace wd
{

class ThreadPool
{
    friend class WorkerThread;
public:
    ThreadPool(int, int);

    // 开启线程池的运行
    void start();
    // 停止线程池的运行
    void stop();
    void addTask(Task *);

private:
    // 只面向任务线程,放在了私有区域
    // 每一个子线程都要做的
    void doTask();

private:
    vector<unique_ptr<Thread>> _threads;
    int _threadNum;
    int _queSize;
    TaskQueue _taskque;
    bool _isExit;

};


} // end of namespace wd


#endif

