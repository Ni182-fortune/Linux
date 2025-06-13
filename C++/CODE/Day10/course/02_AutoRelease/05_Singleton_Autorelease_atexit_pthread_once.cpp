#include <stdlib.h> // 用于使用atexit函数注册destroy
#include <iostream>
using std::cout;
using std::endl;

// 单例：
// 1.全局该类只有一个实例对象，需要保证构造函数不能被任意调用
// 2.需要提供一个静态的函数，将创建出来的对象或者存在的对象暴露给外界
// 3.需要避免拷贝
// 4.单例对象创建在堆区，会有new，也需要成对出现delete

class Singleton{
public:
    // 获取单例的唯一入口
    static Singleton *getInstance(){
        // phread_once可以保证init函数只会被调用一次
        pthread_once(&once_control, init);
        return _pInstance;
    }
    
    void print(){
        cout << "Singleton::print()" << endl; 
    }
    

    // 禁止单例对象的拷贝构造和赋值操作
    // 保证单例的唯一性
    Singleton(const Singleton & rhs) = delete;
    Singleton & operator=(const Singleton & rhs) = delete;

private:
    // 阻止外部通过new Singleton()创建实例
    Singleton(){}
    // 不希望用户自己调用delete函数，我们进行封装
    ~Singleton(){}
    // 用于保存唯一的实例地址
    static Singleton *_pInstance;
    
    // 希望自动调用，但不希望用户能够调用
    static void destroy(){
        if(_pInstance){
            delete _pInstance;
            _pInstance = nullptr;
        }
    }

    static pthread_once_t once_control;
    
    static void init(){
        _pInstance = new Singleton();
        atexit(destroy);
    }

};
Singleton *Singleton::_pInstance = nullptr;
pthread_once_t Singleton::once_control = PTHREAD_ONCE_INIT;

void test(){
    Singleton::getInstance()->print();
}

int main()
{
    test();
    return 0;
}

