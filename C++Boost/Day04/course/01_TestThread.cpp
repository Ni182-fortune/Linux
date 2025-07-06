#include <iostream>
#include <unistd.h>
#include <thread>

using std::cout;
using std::endl;
using std::thread;

void threadFunc()
{
    cout << "void threadFunc()" << endl;
}


int main()
{
    cout << "int main()" << endl;
    thread th(threadFunc);
    cout << "===========" << endl;
    
    th.join();

    cout << "main finish..." << endl;
    return 0;
}

