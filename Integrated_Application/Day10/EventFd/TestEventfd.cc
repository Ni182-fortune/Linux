#include "Eventfd.hpp"
#include <unistd.h>
#include <time.h>
#include <stdlib.h>

#include <iostream>
#include <thread> //C++11线程库函数

using std::cout;
using std::endl;


// C++中的结构体
struct Mytask
{
    void process()
    {
        srand(time(nullptr));
        int num = rand() % 100;
        printf("make a number: %d\n", num);
    }
};

int main()
{
    wd::Eventfd event(std::bind(&Mytask::process, Mytask()));
    // 创建线程对象
    std::thread th(std::bind(&wd::Eventfd::start, &event));
    
    // 主线程通知子线程执行任务
    int cnt = 10;
    while(cnt-- > 0)
    {
        sleep(2);
        event.notify();
        cout << "\nmain thread notify cnt = " << cnt << endl;
    }

    sleep(6);
    event.stop();
    th.join();
    return 0;
}

