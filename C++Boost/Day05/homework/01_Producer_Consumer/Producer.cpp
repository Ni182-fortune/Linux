#include "Producer.h"
#include "TaskQueue.h"
#include <time.h>
#include <stdlib.h>
#include <iostream>

using std::cout;
using std::endl;

Producer::Producer()
{
}

Producer::~Producer()
{
}

void Producer::produce(TaskQueue &taskQue)
{
    ::srand(::clock());
    int count = 20;
    while(count--)
    {
        // 产生随机数
        int num = ::rand() % 100;
        // 将随机数存储到queue中
        taskQue.push(num);
        cout << "Producer: " << num << endl;

    }

}
