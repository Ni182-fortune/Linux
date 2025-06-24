#include <iostream>
#include <vector>
#include <string.h>
#include <string>
using std::cout;
using std::endl;
using std::vector;
using std::string;

void test(){
    vector<char> character = {'h', 'e', 'l', 'l', 'o'};
    // 利用迭代器范围构造string
    cout << endl << "方法1:利用迭代器范围构造string" << endl;
    string s(character.begin(), character.end());
    cout << s << endl;
    cout << endl << "方法2:利用data()和size()" << endl;
    vector<char> character2 = {'w', 'o', 'r', 'l', 'd'};
    string s2(character2.data(), character2.size());
    cout << s2 << endl;
}

int main()
{
    test();
    return 0;
}

