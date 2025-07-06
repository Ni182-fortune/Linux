#include <iostream>
#include <thread>
#include <functional>

using std::cout;
using std::endl;
using std::thread;
using std::bind;

void threadFunc(int x)
{
    cout << "void threadFunc(int)" << endl;
    cout << "x = " << x << endl;
    cout << "child2 thread id = " << std::this_thread::get_id() << endl;
}

int main()
{
    cout << "main thread id = " << std::this_thread::get_id() << endl;
    
    thread th(bind(threadFunc, 9));

    cout << "child thread id = " << th.get_id() << endl;
    
    th.join(); // 让主线程等待子线程

    return 0;
}

