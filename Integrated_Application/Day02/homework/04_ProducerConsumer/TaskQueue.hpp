#ifndef _TaskQueue_H_ 
#define _TaskQueue_H_

#include "MutexLock.hpp"
#include "Condition.hpp"

#include <queue>
using std::queue;

namespace wd
{

class TaskQueue
{
public:
    TaskQueue(int);
    bool empty();
    bool full();
    void push(int);
    int pop();
    // 初始队列中的商品数为8
    void initQueue(int initialSize);


private:
    queue<int> _que;
    unsigned int        _queSize;
    MutexLock  _mutexObj;
    Condition  _notFull;
    Condition  _notEmpty;

};

} // end of namespace wd


#endif

