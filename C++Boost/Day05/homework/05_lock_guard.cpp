#include <iostream>
#include <mutex>
#include <thread>

using std::cout;
using std::endl;
using std::mutex;
using std::thread;
using std::lock_guard;

int gCnt = 0;

mutex mtx;

void threadFunc()
{
    for(size_t idx = 0; idx != 1000000; ++idx)
    {
        //使用了RAII的思想，利用栈对象的生命周期管理资源。
        lock_guard<mutex> lg(mtx);//lg栈对象
        ++gCnt;
        //xxx  不加锁
        /* lock_guard<mutex> lg2(mtx);//lg栈对象 */
        //yyy  加锁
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

