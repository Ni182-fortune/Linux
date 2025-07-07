#include <iostream>
#include <thread>
#include <mutex>

using std::cout;
using std::endl;
using std::thread;
using std::mutex;

mutex mt;

int gCnt = 0;

void threadFunc()
{
    cout << "void threadFunc()" << endl;
    for(size_t idx = 0; idx != 10000; ++idx)
    {
        mt.lock();
        ++gCnt;
        mt.unlock();
    }
}

void test(){
    cout << "gCnt = " << gCnt << endl;
    thread th1(threadFunc);
    cout << "gCnt = " << gCnt << endl;
    thread th2(threadFunc);
    cout << "gCnt = " << gCnt << endl;
    th1.join();
    cout << "gCnt = " << gCnt << endl;
    th2.join();
    cout << "gCnt = " << gCnt << endl;

}

int main()
{
    test();
    return 0;
}

