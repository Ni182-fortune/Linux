#include "ThreadPool.hpp"
#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>

#include <memory>

using std::unique_ptr;

class MyTask
:public wd::Task
{
public:
    void process() override
    {
        srand(time(nullptr));
        int num = rand() % 100;
        printf("produce a number: %d\n", num);
        sleep(1);

    }
    
};

int main()
{
    wd::ThreadPool threadpool(4, 10);
    threadpool.start();

    unique_ptr<wd::Task> task(new MyTask);
    int cnt = 20;
    while(cnt-- > 0)
    {   
        // 在主线程中添加任务
        threadpool.addTask(task.get());
        printf("main thread cnt : %d\n", cnt);

    }

    // 停止线程池的运行
    threadpool.stop();
    printf("main thread is exiting\n");
    return 0;
}

