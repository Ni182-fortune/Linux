#ifndef __MutexLock_H__
#define __MutexLock_H__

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


} // end of namesapce wd





#endif

