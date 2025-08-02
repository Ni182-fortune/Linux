#include "ThreadPool.hpp"

#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>

class MyTask
{
public:
    void process() 
    {
        srand(time(nullptr));
        /* srand(clock()); */
        int number = rand() % 100;
        printf("Mytask::process: produce a number %d\n", number);
        sleep(1);
    }
};

int main()
{
    wd::ThreadPool threadpool(4, 10);
    threadpool.start();

    int cnt = 20;
    while(cnt-- > 0) {
        //主线程中添加任务
        threadpool.addTask(std::bind(&MyTask::process, MyTask()));
        printf("main thread cnt: %d\n", cnt);
    }

    //停止线程池的运行
    threadpool.stop();
    printf("main thread is exiting\n");
    return 0;
}
