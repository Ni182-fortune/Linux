#include <iostream>
#include <string>
using std::cout;
using std::endl;
using std::cin;
using std::string;
void check_stream_status(){
    cout << "goodbit:" << cin.good() << endl
        << "failbit:" << cin.fail() << endl
        << "badbit:" << cin.bad() << endl
        << "eofbit:" << cin.eof() << endl;
}

void test(){
    int num;
    cin >> num;
    check_stream_status();
    cout << "=====================" << endl;
}

void test2(){
    int num2;
    cout << "第一次录入" << endl;
    cin >> num2;
    cout << "录入的数字为:" << num2 << endl;
    cout << "第二次录入，录入一个错误的数字" << endl;
    cin >> num2;
    check_stream_status();
    if(cin.fail()){
        cin.clear();
        cin.ignore(1024, '\n');
    }
    cout << endl;
    check_stream_status();
    cout << "第三次录入一个字符串" << endl;
    string word;
    cin >> word;
    cout << "录入的字符串为：" << word << endl;
}

void test3(){
    int num3;
    while(1){
        cin >> num3;
        if(cin.good()){
            cout << "number = " << num3 << endl;
            return;
        }else if(cin.fail()){
            cout << "当前录入的不是一个数字，请重新输入" <<endl;
            cin.clear();
            cin.ignore(1024, '\n');
        }else if(cin.bad() || cin.eof()){
            cout << "当前流出现问题，暂时无法使用" << endl;
        }
    }
}

void test4(){
    int num1, num2;
    cin >> num1 >> num2;
    cout << num1 << "," << num2 << endl;
}

void test5(){
    int num5;
    cin >> num5;
    if(cin.good()){
        cout << "num5=" << num5 << endl;
    }
    if(cin){
        cout << "num5=" << num5 << endl;
    }
}
int main()
{
    test5();
    return 0;
}

