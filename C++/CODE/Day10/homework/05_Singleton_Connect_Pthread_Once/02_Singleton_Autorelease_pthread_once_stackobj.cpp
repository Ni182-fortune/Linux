#include <iostream>
using std::cout;
using std::endl;

class Singleton{
public:
    static void init(){
        if(_pInstance == nullptr){
            _pInstance = new Singleton();
        }
    }

    static Singleton *getInstance(){
        pthread_once(&once_control, init);    
        return _pInstance;
    }

    void print(){
        cout << "Singleton::print()" << endl;
    }
#if 0 
    // 单例的代码改动之处1，需要将destroy函数删除   
    static void destroy(){
        if(_pInstance){
            delete _pInstance;
            _pInstance = nullptr;
        }
    }
#endif
    // 单例的代码改动之处2
    // 栈对象需要设置为单例的友元类
    friend class AutoRelease;
    Singleton(const Singleton & rhs) = delete;
    Singleton & operator=(const Singleton & rhs) = delete;
    
private:
    Singleton(){}
    ~Singleton(){}
    static Singleton *_pInstance;
    static pthread_once_t once_control;
};
Singleton *Singleton::_pInstance = nullptr;
pthread_once_t Singleton::once_control = PTHREAD_ONCE_INIT;
// 使用另一个栈对象来托管资源
// 和之前的两层结构的代码基本一样

class AutoRelease{
public:
    AutoRelease(Singleton *p)
    :_ps(p)
    {

    }

    ~AutoRelease(){
        if(_ps){
            delete _ps;
            _ps = nullptr;
        }
    }

    Singleton *operator->(){
        return _ps;
    }
private:
    Singleton *_ps;
};

void test(){
    AutoRelease ar(Singleton::getInstance());
    // 原因在于两个er对象里面所托管的指针是存储的同一个地址
    // 然后分别进行的销毁回收
    // AutoRelease ar2(Singleton::getInstance());
    
    // 要注意：
    //(1)如果还手动调用了Singleton类的destroy函数
    //会导致double free问题，所以可以删掉destroy函数
    //将回收堆上的单例对象的工作完全交给AutoRelease对象
    //(2)不能用多个AutoRelease对象托管同一个堆上的单例对象
    // 能够保持在ar中的调用和裸指针中的调用行为一致 
    ar->print(); 
}

int main()
{
    test();
    return 0;
}

