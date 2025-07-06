#include <iostream>
#include <thread>

using std::cout;
using std::endl;
using std::thread;
    
int main()
{
    cout << "main thread id = " << std::this_thread::get_id() << endl;
    thread th([](int x){
                cout << "void threadFunc(int)" << endl;
                cout << "x = " << x << endl;
                cout << "child2 thread id = " << std::this_thread::get_id() << endl;
              }, 7);
    
    cout << "child thread id = " << th.get_id() << endl;
    th.join();
    return 0;
}

