#include <iostream>
using std::cout;
using std::endl;

inline int max(int a, int b){
    return a > b ? a : b;
}

void test(){
    cout << max(3, 5) << endl;
}

int main()
{
    test();
    return 0;
}

