#include <iostream>
#include <vector>
using std::cout;
using std::endl;
using std::vector;

void display(vector<int> &num){
    cout << "num: ";
    for(auto & elem: num){
        cout << elem << " ";
    }
    cout << endl;
    cout << "size: " << num.size() << endl;
    cout << "capacity: " << num.capacity() << endl;
    cout << endl;
}

void test(){
    vector<int> num = {10, 20, 30, 40, 50};
    vector<int>::iterator it = num.begin();
    it += 2;
    cout << "it = " << *it << endl;
    display(num);
    num.insert(it, 100);
    it = num.begin();
    cout << "it = " << *it << endl;
    display(num);
    num.insert(it, 20, 24);
    it = num.begin();
    cout << "it = " << *it << endl;
    display(num);
    num.insert(it, 111);
    it = num.begin();
    cout << "it = " << *it << endl;
    display(num);
}

void test2(){
    // 暂未弄清楚
    vector<int> num = {10, 20, 30, 40, 50};
    vector<int>::iterator it = num.begin();
    vector<int>::iterator temp;
    cout << "it = " << *it << endl;
    display(num);
    temp = num.insert(it, 100);
    cout << "temp = " << *temp << endl;
    display(num);
    temp = num.insert(it, 20, 24);
    cout << "temp = " << *temp << endl;
    display(num);
    temp = num.insert(it, 111);
    cout << "temp = " << *temp << endl;
    display(num);
}
int main()
{
    test();
    return 0;
}

