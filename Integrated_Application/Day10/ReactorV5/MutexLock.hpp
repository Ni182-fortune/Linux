#ifndef __MutexLock_H_
#define __MutexLock_H_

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
    
    // 获取锁
    pthread_mutex_t *getMutexLockPtr()
    {
        // 用引用确保使用的是同一把锁
        return &_mutex;
    }

private:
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

