#include <iostream>
#include <string>
#include <vector>
#include <cstring>
using std::cin;
using std::cout;
using std::endl;
using std::string;
using std::vector;
using std::istream;
using std::ostream;

class String{
public:
    String()
    :_pstr(new char[1]())
    {

    }
    String(const char *pstr)
    :_pstr(new char[strlen(pstr) + 1] ())
    {
        strcpy(_pstr, pstr);
    }
    String(const String & rhs)
    :_pstr(new char[strlen(rhs._pstr) + 1] ())
    {
        strcpy(_pstr, rhs._pstr);
    }
    ~String(){
        if(_pstr){
            delete [] _pstr;
            _pstr = nullptr;
        }
    }
    String &operator=(const String & rhs){
        if(this != &rhs){
            delete [] _pstr;
            _pstr = new char[strlen(rhs._pstr) + 1] ();
            strcpy(_pstr, rhs._pstr);
        }
        return *this;
    }
    String &operator=(const char *pstr){
        //实际这一步调用的是上述的重载函数形式
        String temp(pstr);
        *this = temp;
        return *this;
    }

    String &operator+=(const String & rhs){
        char *temp = new char[strlen(_pstr) + strlen(rhs._pstr) + 1]();
        strcpy(temp, _pstr);
        strcat(temp, rhs._pstr);
        delete [] _pstr;
        _pstr = temp;
        return *this;
    }
    String &operator+=(const char *pstr){
        String temp(pstr);
        *this += temp;
        return *this;
    }

    char &operator[](std::size_t index){
        if(index >= size()){
            static char nullchar = '\0';
            return nullchar;
        }
        return _pstr[index];
    }
    //只读模式
    const char &operator[](std::size_t index) const{
        if(index >= size()){
            static char nullchar = '\0';
            return nullchar;
        }
        return _pstr[index];
    }

    std::size_t size() const{
        return strlen(_pstr);
    }
    const char* c_str() const{
        return _pstr;
    }
    friend bool operator==(const String & lhs, const String & rhs);
	friend bool operator!=(const String & lhs, const String & rhs);

	friend bool operator<(const String & lhs, const String & rhs);
	friend bool operator>(const String & lhs, const String & rhs);
	friend bool operator<=(const String & lhs, const String & rhs);
	friend bool operator>=(const String & lhs, const String & rhs);

	friend std::ostream &operator<<(std::ostream &os, const String &s);
	friend std::istream &operator>>(std::istream &is, String &s);
    
private:
    char *_pstr;
};

bool operator==(const String & lhs, const String & rhs){
    return (strcmp(lhs._pstr, rhs._pstr) == 0);
}
bool operator!=(const String & lhs, const String & rhs){
    return (strcmp(lhs._pstr, rhs._pstr) != 0);
}

bool operator<(const String & lhs, const String & rhs){
    return (strcmp(lhs._pstr, rhs._pstr) < 0);
}
bool operator>(const String & lhs, const String & rhs){
    return (strcmp(lhs._pstr, rhs._pstr) > 0);
}
bool operator<=(const String & lhs, const String & rhs){
    return (strcmp(lhs._pstr, rhs._pstr) <= 0);
}
bool operator>=(const String & lhs, const String & rhs){
    return (strcmp(lhs._pstr, rhs._pstr) >= 0);
}

std::ostream &operator<<(std::ostream &os, const String &s){
    os << s._pstr;
    return os;
}
std::istream &operator>>(std::istream &is, String &s){
    if(s._pstr){
        delete [] s._pstr;
    }
    vector<char> _input;
    char c;
    while((c = is.get()) != '\n'){
        _input.push_back(c);
    }
    //统计vector的长度
    char *temp = new char[_input.size() + 1]();
    for(size_t i = 0; i < _input.size(); i++){
        temp[i] = _input[i];
    }
    s._pstr = temp;
    return is;
}

//以下三个函数全部利用了函数重载来进行实现
String operator+(const String & lhs, const String & rhs){
    String temp(lhs);
    temp += rhs;
    return temp;
}
String operator+(const String & lhs, const char *pstr){
    String temp(lhs);
    temp += pstr;
    return temp;
}
String operator+(const char *pstr, const String & rhs){
    String temp(pstr);
    temp += rhs;
    return temp;
}

void test(){
    String s;
    String s1 = "hello";
    cout << s1 << endl;
    String s2 = s1;
    cout << s2 << endl;
    cout << "==============" << endl;
    
    s2 = "world";
    s1 += s2;
    cout << s1 << endl;
    cout << "==============" << endl;
    String s3 = "Computer";
    s3 += s3;
    cout << s3 << endl;

    cout << "==============" << endl;
    const String s4("hello, world");
    cout << s4[0] << endl;
    cout << "===============" << endl;
    cout << "请输入一个字符串" << endl;
    String s5;
    cin >> s5;
    cout << s5 << endl;
}

int main()
{
    test();
    return 0;
}

