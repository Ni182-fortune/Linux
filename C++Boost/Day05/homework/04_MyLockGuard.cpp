#include <iostream>
#include <mutex>
#include <thread>

using std::cout;
using std::endl;
using std::mutex;
using std::thread;

mutex mt;

int gCnt = 0;

class MutexLockGuard
{
public:
    // 在构造函数中上锁
    MutexLockGuard(mutex &mt)
    :_mt(mt)
    {
        _mt.lock();
    }

    // 在析构函数中解锁
    ~MutexLockGuard()
    {
        _mt.unlock();
    }

private:
    mutex &_mt;

};

void threadFunc()
{
    for(size_t idx = 0; idx != 1000000; ++idx)
    {
        //利用栈对象的生命周期管理资源，使用的是RAII的思想
        MutexLockGuard mlg(mt);//mlg栈对象
        ++gCnt;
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

