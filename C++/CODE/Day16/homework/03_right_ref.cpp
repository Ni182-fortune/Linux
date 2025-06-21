#include <iostream>
using std::cout;
using std::endl;

int && func(){
        //
}
void test(){
   int a = 10;
   int & ref1 = a;
   // int & ref2 = 10; error:无法用左值绑定右值
   // 只有用const修饰后延长10的生命周期后，才能用左值进行绑定
   const int & ref3 = 10;
   // int && ref4 = a; error:无法用右值绑定左值
   int && ref5 = 10;
   // 能够取地址操作的一定是左值,所以右值引用是左值
   cout << &ref5 << endl;
   // 右值没有名称，是无法进行取地址操作的
   // cout << &func() << endl; error
}

int main()
{
    test();
    return 0;
}

