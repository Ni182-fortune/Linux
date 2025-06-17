#include <iostream>
#include <string>
using std::cout;
using std::endl;
using std::string;

/*
union String {
    string s1;
    string s2;
    string s3;
    int *pInt;
};
*/

void test(){
    string s1("hello");
    string s2("hello world");
    string s3("hello world, hello c++, hello python");
    int *pInt = new int ();
    cout << "s1: " << &s1 << endl;
    cout << "s2: " << &s2 << endl;
    cout << "s3: " << &s3 << endl;
    cout << "pInt: " << pInt << endl;
    cout << "s1.c_str(): " << (void *)s1.c_str() << endl;
    cout << "s2.c_str(): " << (void *)s2.c_str() << endl;
    cout << "s3.c_str(): " << (void *)s3.c_str() << endl;

}

int main()
{
    test();
    return 0;
}

