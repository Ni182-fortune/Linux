#include "Consumer.h"
#include "TaskQueue.h"
#include <iostream>
#include <thread>
#include <chrono>

using std::cout;
using std::endl;

Consumer::Consumer()
{
}

Consumer::~Consumer()
{
}

void Consumer::consume(TaskQueue &taskQue)
{
    int count = 20;
    while(count--)
    {
        int num = taskQue.pop();
        cout << "Consumer: " << num << endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

