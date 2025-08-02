#ifndef __Task_H_
#define __Task_H_

namespace wd
{

class Task
{
public:
    virtual ~Task(){}

    virtual void process() = 0;


};


} // end of namespace wd

#endif

