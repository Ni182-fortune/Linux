#include <iostream>
#include <string>
#include <functional>

using std::cout;
using std::endl;
using std::string;
using std::function;

void test(){
    int num = 100;
    function<void(int)> f = [&num](int value){
        cout << "num = " << num << endl;
        num++;
        cout << "num = " << num << endl;
        cout << "value = " << value << endl; 
    };

    f(10);
    f(20);

    function<void(string)> f2 = [&num](string name){
        cout << "name: " << name << endl;
        ++num;
        cout << "num = " << num << endl;
    };
    f2("hello");
    f2("world");
}

int main()
{
    test();
    return 0;
}

