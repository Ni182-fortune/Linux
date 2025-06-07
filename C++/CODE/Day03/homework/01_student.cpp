#include <iostream>
#include <cstring>
using std::cout;
using std::endl;

class Student{
private:
    int _id;
    char * _name;
    int _age;
public:
    Student()
    : _name(new char())
    {
    }
    // 构造函数
    Student(int id, const char *name, int age)
    :_id(id)
    ,_name(new char[strlen(name) + 1]())
    ,_age(age)
    {
        strcpy(_name, name);
    }
    
    // 拷贝构造函数
    Student(const Student &rsh)
    :_id(rsh._id)
    ,_name(new char[strlen(rsh._name) + 1 ]())
    ,_age(rsh._age)
    {
        strcpy(_name, rsh._name);
    }
    
    // 赋值运算符函数
    Student & operator = (const Student &rsh){
        if(this != &rsh){
            delete [] _name;
            _name = new char[strlen(rsh._name) + 1] ();
            _id = rsh._id;
            strcpy(_name, rsh._name);
            _age = rsh._age;
        }
        return *this;
    }
    void print(){
        cout << "id: " << _id << "  name: " << _name << "  age: " << _age << endl;
    }
};
void test(){
    Student zs(10, "zs", 20);
    cout << "原始信息：";
    zs.print();
    cout << endl;
    Student ls(zs);
    cout << "复制信息：";
    ls.print();
    cout << endl;
    Student ww;
    ww = zs;
    cout << "赋值信息: ";
    ww.print();
    cout << endl;

}

int main()
{
    test();
    return 0;
}

