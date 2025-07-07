#ifndef _CONSUMER_H_
#define _CONSUMER_H_

class TaskQueue; // 前向声明

class Consumer
{
public:
    Consumer();
    ~Consumer();

    void consume(TaskQueue &taskQue);
};


#endif

