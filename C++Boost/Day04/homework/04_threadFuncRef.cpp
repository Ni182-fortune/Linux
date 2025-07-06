#include <iostream>
#include <thread>

using std::cout;
using std::endl;
using std::thread;

void threadFunc(int x)
{
    cout << "void threadFunc()" << endl;
    cout << "x = " << x << endl;
    cout << "child2 thread id = " << std::this_thread::get_id() << endl;
}

int main()
{
    cout << "main thread id = " << std::this_thread::get_id() << endl;
    typedef void (&pFunc)(int);
    pFunc f = threadFunc;
    thread th(f, 4);
    cout << "child thread id = " << th.get_id() << endl;
    th.join();
    return 0;
}

