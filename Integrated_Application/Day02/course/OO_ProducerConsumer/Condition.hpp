#ifndef _Condition_H_
#define _Condition_H_

#include "Noncopyable.hpp"

#include <pthread.h>

namespace wd
{

class MutexLock;

class Condition
    :private Noncopyable
{
public:
    Condition(MutexLock &);
    ~Condition();

    void wait();
    void notifyOne();
    void notifyAll();

private:
    pthread_cond_t _cond;
    MutexLock & _mutexObj;


};


} // end of namespace wd

#endif

