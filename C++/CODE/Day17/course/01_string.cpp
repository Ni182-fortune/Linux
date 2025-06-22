#include <string.h>
#include <iostream>
using std::cout;
using std::endl;
using std::ostream;

class String{
public:
    // 1.1无参构造函数
    String()
    :_pstr(new char[1]())
    {
        cout << "String()" << endl;
    }

    // 1.2有参构造函数
    String(const char *pstr)
    :_pstr(new char[strlen(pstr) + 1]())
    {
        cout << "String(const char*)" << endl;
        strcpy(_pstr,_pstr);
    }

    // 2.拷贝构造函数
    String(const String & rhs)
    :_pstr(new char[strlen(rhs._pstr) + 1]())
    {
        cout << "String(const String &)" << endl;
        strcpy(_pstr, rhs._pstr);
    }

    // 3.移动构造函数 String s = String("hello");
    String(String && rhs)
    :_pstr(rhs._pstr)
    {
        cout << "String(String &&)" << endl;
        // 左操作数的指针指向右操作数申请的堆空间
        // 让右值的指针断开和堆空间的联系
        rhs._pstr = nullptr;
    }

    // 4.赋值运算符函数
    String & operator=(const String & rhs){
        cout << "String & operator=(const String &)" << endl;
        if(this != &rhs){
            delete [] _pstr;
            _pstr = new char[strlen(rhs._pstr) + 1]();
            strcpy(_pstr, rhs._pstr);
        }
        return *this;
    }

    // 5.移动赋值运算符函数
    String & operator=(String && rhs){
        cout << "String & operator=(String &&)" << endl;
        if(this != &rhs){
            delete [] _pstr;
            _pstr = rhs._pstr;
            rhs._pstr = nullptr;
    
        }
        return *this;
    }

    // 6.析构函数
    ~String(){
        cout << "~String()" << endl;
        if(_pstr){
            delete [] _pstr;
            _pstr = nullptr;
        }
    }

    friend ostream & operator << (ostream & os, const String & rhs);
    
private:
    char *_pstr;
};

ostream & operator << (ostream & os, const String & rhs){
    if(rhs._pstr){
        os << rhs._pstr;
    }
    return os;
}

void test(){
    String s("hello");
    s = String("world");
    cout << s << endl;
    //===========================
    //这个操作会调用赋值运算符函数
    s = s;
    //下面这个操作会调用什么呢？？移动赋值运算符函数
    s = std::move(s);
    cout << s << endl;
}

String globalStr("global");
String func(){
    return globalStr;
}

String func2(){
    String localStr("local");
    return localStr;
}

void test2(){
    func();
    cout << "==================" << endl;
    func2();
}

int main()
{
    test2();
    return 0;
}

