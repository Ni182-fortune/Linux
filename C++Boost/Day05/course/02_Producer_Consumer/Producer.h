#ifndef _PRODUCER_H_
#define _PRODUCER_H_

class TaskQueue; // 前向声明

class Producer
{
public:
    Producer();
    ~Producer();
    void produce(TaskQueue &taskQue);
};
#endif

