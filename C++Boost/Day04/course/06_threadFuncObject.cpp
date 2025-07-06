#include <iostream>
#include <thread>

using std::cout;
using std::endl;
using std::thread;

class Example 
{
public:
    void operator()(int x)
    {
        cout << "void threadFunc(int)" << endl;
        cout << "x = " << x << endl;
        cout << "child2 thread id = " << std::this_thread::get_id() << endl;
    }
};


int main()
{
    cout << "main thread id = " << std::this_thread::get_id() << endl;
    Example ex;
    thread th(ex, 6);

    cout << "child thread id = " << th.get_id() << endl;
    th.join(); // 让主线程等待子线程

    return 0;
}

