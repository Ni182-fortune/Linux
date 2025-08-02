#ifndef _Noncopyable_H_ 
#define _Noncopyable_H_

namespace wd
{

class Noncopyable
{

// 定义了protected构造函数的类为抽象类
protected:
    Noncopyable() {}
    ~Noncopyable () {}

    Noncopyable(const Noncopyable &) = delete;
    Noncopyable & operator=(const Noncopyable &) = delete; 

};

} // end of namespace wd

#endif

