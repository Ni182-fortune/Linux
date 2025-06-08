#include <iostream>
using std::cout;
using std::endl;

void func(int x = 0, int y = 0);

void func(int x, int y){
    cout << x << "," << y << endl;
}

void func2(int a, int b = 0, int c = 0, int d = 0){
    cout << a << "," << b << "," << c << "," << d <<endl;
}

void test(){
    func(1, 2);
    func();
    func2(1,2,3,4);
    func2(1);
}



int main()
{
    test();
    return 0;
}

