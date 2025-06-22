#include <iostream>
#include <memory>
using std::cout;
using std::endl;
using std::shared_ptr;
using std::weak_ptr;

class Child;

class Parent{
public:
    Parent()
    {
        cout << "Parent()" << endl;
    }

    ~Parent()
    {
        cout << "~Parent()" << endl;
    }

    shared_ptr<Child> _spChild;
};

class Child{
public:
    Child()
    {
        cout << "Child()" << endl;
    }
    ~Child()
    {
        cout << "~Child" << endl;
    }
    weak_ptr<Parent> _spParent;
};

void test(){
    // 创建两个栈对象sp
    shared_ptr<Parent> spParent(new Parent());
    shared_ptr<Child> spChild(new Child());
    spParent->_spChild = spChild;
    spChild->_spParent = spParent;
}

int main()
{
    test();
    return 0;
}

