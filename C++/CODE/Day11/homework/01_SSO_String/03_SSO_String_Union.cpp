#include <iostream>
#include <string.h>
using std::cout;
using std::endl;
using std::ostream;
class SSOString{
public:
    SSOString()
    :_size(0)
    {   
        // 字符串长度小于15, 字符存储位置和string对象的位置相同
        memset(_buffer._array, 0, sizeof(_buffer._array));
    }

    SSOString(const char *pstr)
    :_size(strlen(pstr))
    {
        if(_size <= 15){
            // 存在array
            memset(_buffer._array, 0, sizeof(_buffer._array));
            strcpy(_buffer._array, pstr);
        }else {
            // 存在_pointer
            _buffer._pointer = new char[_size + 1]();
            strcpy(_buffer._pointer, pstr);
        }
    }
    
    ~SSOString(){
        // 字符串长度大于15，存放在堆空间的情况下，需要我们回收堆空间
        if(_size > 15){
            if(_buffer._pointer){
                delete [] _buffer._pointer;
                _buffer._pointer = nullptr;
            }
        }
    }

    SSOString(const SSOString & rhs)
    :_size(rhs._size)
    {
        if(_size <= 15){
            //存放在_array
            memset(_buffer._array, 0, sizeof(_buffer._array));
            strcpy(_buffer._array, rhs._buffer._array);
        } else {
            // 存放在_pointer
            _buffer._pointer = new char[_size + 1]();
            strcpy(_buffer._pointer, rhs._buffer._pointer);
        }
    }

    // 赋值运算符函数
    // 左是15以内，右是15以内：直接处理_array即可
    // 左是15以内，右是15以外：左清空，使用_pointer执行深拷贝
    // 左是15以外，右是15以内：左回收资源，使用_array
    // 左是15以外，右是15以外：先回收左操作数空间，执行深拷贝
    SSOString operator=(const SSOString & rhs){
        //第一步要考虑自赋值问题
        //主要是为了避免资源错误释放和数据损坏
        if(this != &rhs){
            if(_size <= 15){
                memset(_buffer._array, 0, sizeof(_buffer._array));
            } else {
                delete [] _buffer._pointer;
            }

            if(rhs._size <= 15){
                strcpy(_buffer._array, rhs._buffer._array);
            } else {
                _buffer._pointer = new char[rhs._size + 1]();
                strcpy(_buffer._pointer, rhs._buffer._pointer);
            }
            _size = rhs._size;
        }
        return *this;
    }
    
    friend ostream & operator<<(ostream & os, const SSOString & rhs);


private:
    // 每次只可以使用一个数据成员
    union Buffer{
        char *_pointer;
        // 字符串长度15，空字符长度1
        char _array[16];
    };

    Buffer _buffer;
    int _size;
};

//重载输出流运算符
ostream & operator<<(ostream & os, const SSOString & rhs){
    if(rhs._size <= 15){
        os << rhs._buffer._array;
    } else {
        os << rhs._buffer._pointer;
    }
    return os;
} 

void test(){
    SSOString str;
    cout << str << endl;
    SSOString str2("hello");
    cout << str2 << endl;
    SSOString str3("hello,world,hello,python");
    cout << str3 << endl;
}

void test2(){
    SSOString str("hello");
    SSOString str2 = str;
    cout << str2 << endl;

    SSOString str3("hello,worldf,hello,python");
    SSOString str4 = str3;
    cout << str4 << endl;
}

void test3(){
    //赋值运算符测试
    SSOString str("hello");
    SSOString str2("hello,world,hello,python");
    //str = str2;
    str2 = str;
    cout << str2 << endl;
    SSOString str3("hello,world,helloxsssssssssss");
    SSOString str4("worldi,ssssssssssssssssssssss");
    str3 = str4;
    cout << str3 << endl;
}

int main()
{
    test3();
    return 0;
}

