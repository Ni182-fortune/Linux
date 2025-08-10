#ifndef __TaskQueue_H_ 
#define __TaskQueue_H_

#include "Task.hpp"
#include "MutexLock.hpp"
#include "Condition.hpp"

#include <queue>
using std::queue;

namespace wd
{

using ElemType = Task;

class TaskQueue
{
public:
    TaskQueue(int);
    bool empty() const;
    bool full() const;
    void push(ElemType);
    ElemType pop();

    void wakeup();


private:
    queue<ElemType> _que;
    int _queSize;
    MutexLock _mutexObj;
    Condition _notFull;
    Condition _notEmpty;
    bool _flag;

};




} // end of namespace wd





#endif

