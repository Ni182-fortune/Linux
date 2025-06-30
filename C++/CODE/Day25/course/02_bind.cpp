#include <iostream>
using std::cout;
using std::endl;

int func1(){
    cout << "int func1()" << endl;
    return 10;
}

int func2(){
    cout << "int func2()" << endl;
    return 20;
}

void test(){
    // 定义函数指针, 其返回类型是int, 参数列表为空
    typedef int (*pFunc)(); // 函数指针(C语言写法)
    using pFunc3 = int(*)(); // 函数指针(C++写法)
    
    // 回调函数使用步骤: 注册回调函数 + 执行回调函数
    pFunc f = func1;
    cout << "--------------------" << endl;
    cout << "f() = " << f() << endl; // 执行回调函数

    pFunc3 p = func2;
    cout << "-----------------------" << endl;
    cout << "p() = " << p() << endl;
}

int main()
{
    test();
    return 0;
}

