#include <iostream>
#include <thread>
#include <functional>

using std::cout;
using std::endl;
using std::thread;
using std::function;
using std::bind;

void threadFunc(int x)
{
    cout << "void threadFunc()" << endl;
    cout << "x = " << x << endl;
    cout << "child2 thread id = " << std::this_thread::get_id() << endl;

}

int main()
{
    cout << "child thread id = " << std::this_thread::get_id() << endl;

    /* function<void(int)> f = threadFunc; // 直接包装函数指针 */
    function<void(int)> f = bind(threadFunc, std::placeholders::_1);
    thread th(f, 8);

    cout << "child thread id = " << th.get_id() << endl;
    th.join();
    return 0;
}

