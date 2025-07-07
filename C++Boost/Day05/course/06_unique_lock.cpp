#include <iostream>
#include <mutex>
#include <thread>

using std::cout;
using std::endl;
using std::mutex;
using std::thread;
using std::unique_lock;

int gCnt = 0;

mutex mt;

void threadFunc()
{   for(size_t idx = 0; idx != 1000000; ++idx)
    {
        // 使用了RAII的思想,利用栈对象的生命周期管理资源
        unique_lock<mutex> ul(mt);
        ++gCnt;
        ul.unlock();
        ul.lock();
        ul.unlock();

    }
}


void test(){
    thread thA(threadFunc);
    thread thB(threadFunc);

    thA.join();
    thB.join();

    cout << "gCnt = " << gCnt << endl;
}

int main()
{
    test();
    return 0;
}

