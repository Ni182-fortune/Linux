#include "Condition.hpp"
#include "MutexLock.hpp" // 需要获取锁的具体实现
#include <pthread.h>

namespace wd
{

Condition::Condition(MutexLock &m)
    :_mutexObj(m)
{
    pthread_cond_init(&_cond, NULL);
}

Condition::~Condition()
{
    pthread_cond_destroy(&_cond);
}

void Condition::wait()
{
    pthread_cond_wait(&_cond, _mutexObj.getMutexLockPtr());
}

void Condition::notifyOne()
{
    pthread_cond_signal(&_cond);
}

void Condition::notifyAll()
{
    pthread_cond_broadcast(&_cond);
}

} // end of namespace wd
