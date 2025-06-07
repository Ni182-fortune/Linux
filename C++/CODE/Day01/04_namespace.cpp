#include <iostream>
using std::cout;
using std::endl;
namespace wd{
    int num = 100;
    void func(){
        cout << "func" << endl;
    }
    namespace cpp{
        int num = 200;
        void func(){
            cout << "cpp::func" << endl;
        }
    } // end of namespace cpp
} // end of namespace wd




void test(){
    cout << wd::num << endl;
    wd::func();
    cout << wd::cpp::num << endl;
    wd::cpp::func();
    using namespace wd::cpp;
    cout << num << endl;
    using wd::cpp::num;
    using wd::cpp::func;
    cout << num << endl;
    func();
}

int main()
{
    test();
    return 0;
}

