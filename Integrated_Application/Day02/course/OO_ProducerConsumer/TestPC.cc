#include "ProducerThread.hpp"
#include "ConsumerThread.hpp"
#include "TaskQueue.hpp"

#include <memory>
using std::unique_ptr;

int main()
{
    // 创建一个任务队列(流水线)
    wd::TaskQueue taskque(10);
    // 用智能指针托管一个生产者和一个消费者
    unique_ptr<wd::Thread> producer(new ProducerThread(taskque));
    unique_ptr<wd::Thread> consumer(new ConsumerThread(taskque));
    
    // 开启生产者消费者线程
    producer->start();
    consumer->start();
    
    // 加入子线程
    producer->join();
    consumer->join();
    printf("main thread is exiting\n");

    return 0;
}

