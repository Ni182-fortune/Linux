#include <iostream>
#include <mutex>
#include <thread>

using std::cout;
using std::endl;
using std::mutex;
using std::thread;

// 创建锁的对象
mutex mtx;

int gCnt = 0;

void threadFunc()
{
    for(size_t idx = 0; idx != 1000000; ++idx)
    {
        mtx.lock();
        ++gCnt;
        mtx.unlock();
    }
}

int main()
{
    thread thA(threadFunc);
    thread thB(threadFunc);

    thA.join();
    thB.join();

    cout << "gCnt = " << gCnt << endl;
    return 0;
}

