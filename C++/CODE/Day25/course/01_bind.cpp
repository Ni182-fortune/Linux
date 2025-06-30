#include <iostream>
#include <functional>

using std::cout;
using std::endl;
using std::bind;

int add(int x, int y){
    cout << "add(int, int)" << endl;
    return x + y;
}

int multiply(int x, int y, int z){
    cout << "multiply(int, int, int)" << endl;
    return x * y * z;
}

void test(){
    auto f = bind(add, 10, 20);
    cout << "f() = " << f() << endl;

    cout << endl;
    auto f2 = bind(multiply, 3, 4, 5);
    cout << "f2() = " << f2() << endl;
}

int main()
{
    test();
    return 0;
}

