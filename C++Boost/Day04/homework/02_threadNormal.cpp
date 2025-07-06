#include <iostream>
#include <thread>

using std::cout;
using std::endl;
using std::thread;

void threadFunc(int x)
{
    cout << "void threadFunc(int)" << endl;
    cout << "x = " << x << endl;
    cout << "child2 thread id = " << std::this_thread::get_id() << endl;

}

int main()
{
    cout << "main thread id = " << std::this_thread::get_id() << endl;
    thread th(threadFunc, 2);
    cout << "child thread id = " << th.get_id() << endl;

    th.join();
    return 0;
}

