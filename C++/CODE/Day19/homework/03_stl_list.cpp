#include <iostream>
#include <list>
using std::cout;
using std::endl;
using std::list;

void display(list<int> &num){
    cout << "num: ";
    for(auto & elem: num){
        cout << elem << " ";
    }
    cout << endl;
}

void test(){
    list<int> num = {10, 20, 30, 40};
    display(num);
    list<int>::iterator it = num.begin();
    cout << "------头插法------" << endl;
    num.push_front(1);
    display(num);
    num.push_front(1);
    display(num);
    num.push_front(1);
    display(num);
    cout << "------尾插法------" << endl;
    num.push_back(100);
    display(num);
    num.push_back(100);
    display(num);
    num.push_back(100);
    display(num);
    cout << "------任意位置插入------" << endl;
    num.insert(it, 24);
    display(num);
    num.insert(it, 5, 33);
    display(num);
    num.insert(it, 99);
    display(num);

    
}

int main()
{
    test();
    return 0;
}

