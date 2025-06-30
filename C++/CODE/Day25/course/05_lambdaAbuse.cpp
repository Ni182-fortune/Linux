#include <iostream>
#include <vector>
#include <string>
#include <functional>

using std::cout;
using std::endl;
using std::vector;
using std::string;
using std::function;

vector<function<void(const string &)>> vec;

void test(){
    int num = 100;
    string name("wangdao");
    vec.push_back([num, name](const string &value){
                    cout << "num = " << num << endl;
                    cout << "name = " << name << endl;
                    cout << "value = " << value << endl;
                  });
}

void test2(){
    for(auto & elem: vec){
        elem("hello");
        elem("world");
    }
}

int main()
{
    test();
    test2();
    return 0;
}

