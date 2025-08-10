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
public:
    ThreadPool(int threadNum, int queSize);

    // 开启线程池的运行
    void start();
    // 停止线程池的运行
    void stop();
    // 增加任务
    void addTask(Task &&cb);

private:
    // 每一个子线程都要做的事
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

