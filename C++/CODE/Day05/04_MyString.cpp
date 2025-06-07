#include <cstring>
#include <iostream>
using std::cout;
using std::endl;

class String {
public:
    // 1.构造函数(无参版本)
    String()
    :_pstr(new char[1]())
    {
        cout << "String()" << endl;
    }

    // 2.构造函数(有参版本)
    String(const char *pstr)
    :_pstr(new char[strlen(pstr) + 1]())
    {
        strcpy(_pstr, pstr);
        cout << "String(const char *)" << endl;
    }

    // 3.拷贝构造函数 
    String(const String & rhs)
    :_pstr(new char[strlen(rhs._pstr) + 1]())
    {
        strcpy(_pstr, rhs._pstr);
        cout << "String(const String &)" << endl;
    }

    // 4.赋值运算符函数 
    String & operator = (const String & rhs){
        cout << "String & operator = (const String &)" << endl;
        if(this != &rhs){
            delete [] _pstr;
            _pstr = new char[strlen(rhs._pstr) + 1]();
            strcpy(_pstr, rhs._pstr);
        }
        return *this;
    }

    bool empty() const{
        return (size() == 0);
    }

    int size() const{
        return strlen(_pstr);
    }

    const char * c_str() const{
        return _pstr;
    }
    
    // 5.析构函数
    ~String(){
        if(_pstr){
            delete [] _pstr;
            _pstr = nullptr;
        }
        cout << "~String()" << endl;
    }

    String & append(const String & rhs){
        // 先申请一个临时的空间，足够容纳s1和s2的字符串拼接
        char *temp = new char[strlen(_pstr) + strlen(rhs._pstr) + 1];
        // 复制字符串
        strcpy(temp, _pstr);
        strcat(temp, rhs._pstr);
        // 然后去释放_pstr原先申请的堆空间
        delete [] _pstr;
        _pstr = temp;
        return *this;
    }

    String & append(const char *pstr){
        return append(String(pstr));
    }

private:
  char *_pstr;
};

void test(){
    String s1("Hello ");
    String s2("world");
    cout << s1.size() << endl;
    cout << s2.size() << endl;
    cout << s1.c_str() << ":" << s2.c_str() << endl;
    s1 = s2;
    cout << s1.c_str() << ":" << s2.c_str() << endl;
    cout << s1.empty() << endl;
    
    cout << "==============================" << endl;

    String s3("hello");
    String s4("world");
    s3.append(s4);
    cout << s3.c_str() << endl;
    String s5("hello");
    s5.append(" C++");
    cout << s5.c_str() << endl;
}

int main()
{
    test();
    return 0;
}

