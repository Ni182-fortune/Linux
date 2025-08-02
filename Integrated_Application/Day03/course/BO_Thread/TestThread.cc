#include "Thread.hpp"

#include <unistd.h>
#include <time.h>
#include <stdio.h>

#include <memory>
#include <iostream>
using std::cout;
using std::endl;
using std::unique_ptr;

class MyTask
{
public:
    void process()
    {
        // 设置一个随机数种子
        srand(time(nullptr));
        int cnt = 10;
        while(cnt-- > 0)
        {
            int num = rand() % 100;
            cout << "MyTask::process, produce a number: " << num << endl;
            sleep(1);
        }
    }

    
};

int main()
{
    MyTask task;
    // 在构造函数中注册函数对象
    unique_ptr<wd::Thread> thread(new wd::Thread(std::bind(&MyTask::process, &task)));
    thread->start();
    thread->join();
    printf("main thread is exiting\n");
    return 0;
}

