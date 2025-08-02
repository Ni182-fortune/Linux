#ifndef _ProducerThread_H_
#define _ProducerThread_H_

#include "Thread.hpp"
#include "TaskQueue.hpp"

#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>

class ProducerThread
:public wd::Thread
{
public:
    ProducerThread(wd::TaskQueue &que)
        :_taskque(que)
    {
    }

private:
// 生产者线程要往任务队列里放数据
    void run() override
    {
        int cnt = 20;
        srand(time(nullptr));
        while(cnt-- > 0)
        {
            int num = rand() % 100;
            _taskque.push(num);
            printf("<<<P %d \n", num);
        }
    }


private:
    wd::TaskQueue &_taskque;

};

#endif

