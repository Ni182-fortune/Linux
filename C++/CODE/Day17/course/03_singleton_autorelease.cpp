#include <iostream>
using std::cout;
using std::endl;

// 方式1：使用栈对象来托管
class Singleton{
public:
    static Singleton *getInstance(){
        if(_pInstance == nullptr){
            _pInstance = new Singleton();
        }
        return _pInstance;
    }
    void print(){
        cout << "Singleton::print()" << endl;
    }

    friend class AutoRelease;
private:
    Singleton(){};
    ~Singleton(){};
    Singleton(const Singleton & rhs) = delete;
    static Singleton *_pInstance;
};
Singleton *Singleton::_pInstance = nullptr;

class AutoRelease{
public:
    AutoRelease(Singleton *ps)
    :_ps(ps)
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

    Singleton & operator *(){
        return *_ps;
    }
private:
    Singleton *_ps;
};

void test(){
    AutoRelease ar(Singleton::getInstance());
    ar->print();
    ar.operator->()->print();
    //AutoRelease ar1(Singleton::getInstance());
    //AutoRelease ar2(Singleton::getInstance());
}

int main()
{
    test();
    return 0;
}

