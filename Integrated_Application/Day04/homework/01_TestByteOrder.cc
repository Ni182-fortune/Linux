#include <iostream>
using std::cout;
using std::endl;

void test(){
    int num = 1;
    if(*(char*)&num == 1) // 0x0000 0001(大端模式)
    {
        cout << "电脑为小端模式" << endl;
    }
    else 
    {
        cout << "电脑为大端模式" << endl;
    }
}

int main()
{
    test();
    return 0;
}

