#include "TaskQueue.h"
#include "Producer.h"
#include "Consumer.h"

#include <thread>
#include <iostream>

using std::cout;
using std::endl;
using std::thread;

void test()
{
    TaskQueue taskQue(10);
    
    Producer pro;
    Consumer con;
    
    // 生产者线程
    thread pTh(&Producer::produce, &pro, std::ref(taskQue));
    // 消费者线程
    thread cTh(&Consumer::consume, &con, std::ref(taskQue));

    pTh.join();
    cTh.join();

}

int main()
{
    test();
    return 0;
}
