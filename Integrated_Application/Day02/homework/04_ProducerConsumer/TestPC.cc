#include "ProducerThread.hpp"
#include "ConsumerThread.hpp"
#include "TaskQueue.hpp"

#include <memory>
#include <vector>
using std::unique_ptr;
using std::vector;

int main()
{
    // 创建一个任务队列(流水线)
    wd::TaskQueue taskque(10);
    taskque.initQueue(8);
    
    // 用容器管理生产者和消费者
    vector<unique_ptr<wd::Thread>> producers;
    vector<unique_ptr<wd::Thread>> consumers;


    // 用智能指针托管3个生产者和2个消费者
    for(int i = 0; i < 3; ++i)
    {
        producers.emplace_back(std::make_unique<ProducerThread>(taskque));
    }

    for(int j = 0; j < 2; ++j)
    {
        consumers.emplace_back(std::make_unique<ConsumerThread>(taskque));
    }
    unique_ptr<wd::Thread> producer(new ProducerThread(taskque));
    unique_ptr<wd::Thread> consumer(new ConsumerThread(taskque));
    
    // 开启生产者消费者线程
    for(auto &producer: producers)
    {
        producer->start();
    }
    
    for(auto &consumer: consumers)
    {
        consumer->start();
    }
    
    // 等待子线程结束
    for(auto &producer: producers)
    {
        producer->join();
    }

    for(auto &consumer: consumers)
    {
        consumer->join();
    }

    printf("main thread is exiting\n");

    return 0;
}

