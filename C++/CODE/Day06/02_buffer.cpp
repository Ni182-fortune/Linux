#include <iostream>
#include <unistd.h>
using std::cout;
using std::endl;

void test(){
    for(int i = 0; i < 1025; ++i){
        cout << 'a';
    }    
    sleep(5);
}

int main()
{
    test();
    return 0;
}

