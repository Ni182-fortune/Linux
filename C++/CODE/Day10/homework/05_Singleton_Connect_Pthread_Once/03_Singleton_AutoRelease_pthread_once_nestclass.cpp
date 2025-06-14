#include <iostream>
using std::cout;
using std::endl;

// 内部类AutoRelease唯一的功能便是
// 用来释放单例对象，并不希望被外界所访问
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
    Singleton(const Singleton & rhs) = delete;
    Singleton & operator=(const Singleton & rhs) = delete;

private:
    Singleton(){}
    ~Singleton(){}
    static Singleton *_pInstance;
    class AutoRelease{
    public:
         ~AutoRelease(){
            cout << "~AutoRelease()" << endl;
            if(_pInstance){
                delete _pInstance;
                _pInstance = nullptr;
            }
         } 
    private:

    };
    // 外部类中持有内部类的静态对象
    // 析构函数会在该对象销毁的时候自动调用
    static AutoRelease _ar;
    static pthread_once_t once_control;
};
pthread_once_t Singleton::once_control = PTHREAD_ONCE_INIT;
Singleton *Singleton::_pInstance = nullptr;
// 调用的是无参构造函数
// 返回类型：Singleton::AutoRelease 因为AutoRelease是内部类
// 数据成员名称：Singleton::_ar 使用类名::变量名称
Singleton::AutoRelease Singleton::_ar;

// 使用另一个栈对象来托管资源
// 和之前的两层结构的代码基本一样


void test(){
    Singleton::getInstance()->print();
}

int main()
{
    test();
    return 0;
}

