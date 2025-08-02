#ifndef _ConsumerThread_H_
#define _ConsumerThread_H_

#include "Thread.hpp"
#include "TaskQueue.hpp"

#include <stdio.h>
#include <unistd.h>

class ConsumerThread
:public wd::Thread
{
public:
    ConsumerThread(wd::TaskQueue &que)
    :_taskque(que)
    {}

private:
    // 消费者线程从任务队列中取出数据
    void run() override
    {
        int cnt = 20;
        while(cnt-- > 0)
        {
            int num = _taskque.pop();
            printf(">>>C<<< %d\n", num);
            // 消费者1秒钟取1个数据
            sleep(1);
        }
    }

private:
    wd::TaskQueue & _taskque;

};


#endif

