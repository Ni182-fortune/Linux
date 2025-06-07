#include <iostream>
using std::cout;
using std::endl;

void test(){
    int *p1 = new int[10]();
    for(int  i = 0; i < 10; i++){
        p1[i] = i;
    }
    for(int i = 0; i < 10; i++){
        cout << p1[i] << endl;
    }
    delete [] p1;
}

int main()
{
    test();
    return 0;
}

