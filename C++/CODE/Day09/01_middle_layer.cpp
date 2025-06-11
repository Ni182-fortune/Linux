#include <iostream>
using std::cout;
using std::endl;

class Data{
public:
    int getData() const{
        return _data;
    }
private:
    int _data = 10;
};

class MiddleLayer{
public:
    MiddleLayer(Data *p)
    :_pdata(p)
    {

    }

    ~MiddleLayer(){
        if(_pdata){
            delete _pdata;
            _pdata = nullptr;
        }
    }

    Data *get() const{
        return _pdata;
    }

    Data *operator->(){
        return _pdata;
    }
private:
    Data *_pdata;

};

void test(){
    MiddleLayer m1(new Data());
    cout << m1.operator->()->getData() << endl;
    cout << m1.get()->getData() << endl;
}

int main()
{
    test();
    return 0;
}

