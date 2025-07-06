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
    // 将 void (*)(int) 这个函数指针类型重命名为 pFunc，方便后续使用
    typedef void (*pFunc)(int);
    pFunc f = &threadFunc;
    thread th(f, 3);
    cout << "child thread id = " << th.get_id() << endl;
    th.join();
    return 0;
}

