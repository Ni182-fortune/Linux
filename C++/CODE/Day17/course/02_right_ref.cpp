#include <iostream>
using std::cout;
using std::endl;

int globalNum = 20;
//int && ref = globalNum;不可以绑定的
//使用std::move便可以解决该问题
int && func(){
    return std::move(globalNum);
}
void test(){
    //cout << &func() << endl;error
    int && ref2 = func();
    cout << &ref2 << endl;
}

int main()
{
    test();
    return 0;
}

