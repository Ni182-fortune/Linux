#ifndef _MutexLock_H_ 
#define _MutexLock_H_

// 添加头文件的顺序
// 1.自定义头文件
// 2.C语言头文件
// 3.C++头文件
// 4.第三方库头文件


#include "Noncopyable.hpp"
#include <pthread.h>

namespace wd
{

class MutexLock
    :private Noncopyable
{
public:
    MutexLock();
    ~MutexLock();
    void lock();
    void unlock();
    
    pthread_mutex_t *getMutexLockPtr()
    {
        return &_mutex;
    }

private:
// 私有的数据成员要放在类的最下面
    pthread_mutex_t _mutex;

};

class MutexLockGuard
{
public:
    MutexLockGuard(MutexLock &m)
    :_mutexObj(m)
    {
        _mutexObj.lock();
    }

    ~MutexLockGuard()
    {
        _mutexObj.unlock();
    }

private:
    
    MutexLock &_mutexObj;

};

} // end of namespace wd



#endif

