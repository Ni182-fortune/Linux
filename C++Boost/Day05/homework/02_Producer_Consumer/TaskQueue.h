#ifndef _TASKQUEUE_H_ 
#define _TASKQUEUE_H_

#include <iostream>
#include <queue>
#include <mutex>
#include <condition_variable>

using std::queue;
using std::mutex;
using std::condition_variable;

class TaskQueue
{
public:
    TaskQueue(size_t capacity);
    ~TaskQueue();

    //生产数据与消费数据
    void push(const int &value);
    int pop();

    //判空与判满
    bool empty();
    bool full();

private:
    size_t _capacity; // 任务队列(仓库)的大小
    queue<int> _que; // 存放任务的队列
    mutex _mutex; // 互斥锁
    condition_variable _notEmpty; // 给Producer使用的非空条件变量
    condition_variable _notFull;  // 给Consumer使用的非满条件变量
};


#endif

