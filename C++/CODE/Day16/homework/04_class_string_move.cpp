#include <iostream>
#include <string.h>
using std::cout;
using std::endl;
using std::ostream;

class String{
public:
    // 构造函数
    String(const char *pstr)
    :_pstr(new char[strlen(pstr) + 1]())
    {
        cout << "String(const char*)" << endl;
        strcpy(_pstr, pstr);
    }
    
    // 拷贝构造函数
    String(const String & rhs)
    :_pstr(new char[strlen(rhs._pstr) + 1]())
    {
        cout << "String(const String & rhs)" << endl;
        strcpy(_pstr, rhs._pstr);
    }
    
    // 赋值运算符函数
    String & operator=(const String & rhs){
        cout << "String & operator=(const String &)" << endl;
        if(this != &rhs){
            delete [] _pstr;
            _pstr = new char[strlen(rhs._pstr) + 1]();
            strcpy(_pstr, rhs._pstr);
        }
        return *this;
    }

    // 析构函数
    ~String(){
        cout << "~String()" << endl;
        if(_pstr){
            delete [] _pstr;
            _pstr = nullptr;
        }
    }

    // 移动构造函数
    String(String && rhs)
    :_pstr(rhs._pstr)
    {
        cout << "String(&&)" << endl;
        rhs._pstr = nullptr;
    }

    // 移动赋值运算符函数
    String & operator=(String && rhs){
        cout << "String & operator=(String &&)" << endl;
        if(this != &rhs){
            delete [] _pstr;
            _pstr = rhs._pstr;
            rhs._pstr = nullptr;
        }
        return *this;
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
    String s1("hello");
    String s2 = s1;
    cout << s2 << endl;
    String s3("world");
    s2 = s3;
    cout << s2 << endl;

}

void test2(){
    String s4 = String("hello, c++");
    cout << s4 << endl;
    s4 = String("hello, python");
    cout << s4 << endl;
}
int main()
{
    test2();
    return 0;
}

