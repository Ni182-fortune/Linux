#include <iostream>
#include <set>
using std::cout;
using std::endl;
using std::set;

template <class T>
T add(T t1, T t2){
    return t1 + t2;
}

template <class T>
set<T> addSet(const set<T> & s1, const set<T> & s2){
    set<T> result = s1;
    result.insert(s2.begin(), s2.end());
    return result;
}
void test(){
    int i1 = 10, i2 = 20;
    double d1 = 5.3, d2 = 6.4;
    set<int> mySet = {50, 40};
    set<int> mySet2 = {10, 60};
    set<int> combined = addSet(mySet, mySet2);
    cout << add(i1, i2) << endl;
    cout << add(d1, d2) << endl;
    cout << "合并后的set: " << endl;
    for(int num: combined){
        cout << num << " ";
    }
    cout << endl;
}

int main()
{
    test();
    return 0;
}

