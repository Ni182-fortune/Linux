#ifndef __Condition_H_
#define __Condition_H_

#include "Noncopyable.hpp"
#include <pthread.h>

namespace wd
{

// 类的前向声明,防止出现头文件的循环依赖
class MutexLock;

class Condition
    :private Noncopyable
{
public:
    Condition(MutexLock &m);
    ~Condition();

    void wait();
    void notifyOne();
    void notifyAll();


private:
    pthread_cond_t _cond;
    // 引用占据的空间是一个指针的大小
    MutexLock &_mutexObj;

};


} // end of namespace wd


#endif

