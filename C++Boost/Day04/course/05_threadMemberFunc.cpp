#include <iostream>
#include <thread>

using std::cout;
using std::endl;
using std::thread;

class Example 
{
public:
    void threadFunc(int x)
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
    // 使用&ex方式没有拷贝开销，直接操作原对象
    thread th(&Example::threadFunc, &ex, 5);
    // 以下方式会有拷贝开销，但天然线程安全
    /* thread th(&Example::threadFunc, ex, 5);*/
    cout << "child thread id = " << th.get_id() << endl;
    th.join();

    return 0;
}

