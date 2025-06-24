#include <iostream>
#include <deque>
#include <string>
#include <string.h>
using std::cin;
using std::cout;
using std::endl;
using std::deque;
using std::string;
using std::getline; // 用于读取一行的输入

void display(deque<string> & strs){
    cout << "打印输入的结果: " << endl;
    deque<string>::iterator it = strs.begin();
    for(; it != strs.end(); ++it){
        cout << *it << " ";
    }
    cout << endl;
}

void test(){
    deque<string> strs;
    cout << "请输入string序列(输入q表示结束):" << endl;
    string s;
    while(1){
        getline(cin, s);
        if(s == "q"){
            break;
        }
        strs.emplace_back(s);
    }
    display(strs);
}

int main()
{
    test();
    return 0;
}

