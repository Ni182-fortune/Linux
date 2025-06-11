#include <iostream>
using std::cout;
using std::endl;

class Base{
public:
    Base(int value)
    :_value(value)
    {
    }
    
    int operator+(const Base & rhs) const {
        return rhs._value - _value;
    }
private:
    int _value;
};

void test(){
    int i = 2;
    int j = 7;
    Base x(i);
    Base y(j);
    cout << (x + y == j - i) << endl;
}

int main()
{
    test();
    return 0;
}

