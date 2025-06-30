#include <iostream>
#include <functional>

using std::cout;
using std::endl;
using std::bind;

int add(int x, int y)
{
    cout << "int add(int, int)" << endl;
    return x + y;
}

int multiply(int x, int y, int z)
{
    cout << "int multiply(int, int, int)" << endl;
    return x * y * z;
}

class Example{
public:
    int add(int x, int y){
        cout << "int Example::add(int, int)" << endl;
        return x + y;
    }
};

void test(){
    auto f = bind(add, 10, 20);
    cout << "f() = " << f() << endl;

    cout << endl;
    auto f2 = bind(&multiply, 3, 4, 5);
    cout << "f2() = " << f2() << endl;

    cout << endl;
    Example ex;
    auto f3 = bind(&Example::add, &ex, 11, 22);
    cout << "f3() = " << f3() << endl;
}

int main()
{
    test();
    return 0;
}

