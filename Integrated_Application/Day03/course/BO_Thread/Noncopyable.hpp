#ifndef _Noncopyable_H_
#define _Noncopyable_H_

namespace wd
{

class Noncopyable
{
public:
    Noncopyable(){}
    ~Noncopyable() {}
    
    Noncopyable(const Noncopyable &) = delete;
    Noncopyable &operator=(const Noncopyable &) = delete;

};


} // end of namespace wd


#endif

