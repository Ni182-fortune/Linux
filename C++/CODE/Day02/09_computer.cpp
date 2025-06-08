#include <string.h>
#include <iostream>
using std::cout;
using std::endl;
//创建一个Computer类，品牌、价格；设置品牌、设置价格
class Computer{
public:
    //这两个函数是public公有的权限
    void setBrand(const char * brand){
        strcpy(_brand, brand);
    }

    void setPrice(float price){
        _price = price;
    }
    void print(){
        cout << _brand << ":" << _price << endl;
    }
//这两个数据成员的权限是private私有的
private:
    char _brand[20];
    float _price;
};

//C++里面的struct的功能基本等同于class
//只是默认的访问修饰符是public
struct Person{

    void setAge(int age){
        _age = age;
    }

    int _age;
};

void test(){
    Computer c1;
    c1.setPrice(12000);
    c1.setBrand("Apple Macbook");
    c1.print();
    Person p;
    p._age = 20;
    p.setAge(25);
}

int main()
{
    test();
    return 0;
}


