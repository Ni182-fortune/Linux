#include <iostream>
#include <list>
#include <vector>
#include <string>
using std::cout;
using std::endl;
using std::list;
using std::vector;
using std::string;

template<typename Container>
void display(const Container con){
    for(auto & elem: con){
        cout << elem << " ";
    }
    cout << endl;
}

void test(){
    list<const char *> charList = {"hello", "world"};
    cout << "打印list中的原始数据" << endl;
    display(charList);
    vector<string> strVec;
    for(const char *elem : charList){
        strVec.emplace_back(elem);
    }
    cout << "打印赋值后vector中的数据" << endl;
    display(strVec);
}

int main()
{
    test();
    return 0;
}

