#include "Thread.hpp"

#include <unistd.h>
#include <time.h>
#include <stdlib.h>

#include <iostream>
#include <memory>

using std::cout;
using std::endl;
using std::unique_ptr;

class MyThread
:public wd::Thread
{
    void run() override
    {
        // 设计一个随机数的种子
        srand(time(nullptr));
        int count = 10;
        while(count--)
        {
            int num = rand() % 100;
            cout << "produce a num: " << num << endl;
            sleep(1);
        }
    }

};

int main()
{
    unique_ptr<wd::Thread> up(new MyThread);
    up->start();
    up->join();
    printf("main thread is exiting\n");
    return 0;
}

