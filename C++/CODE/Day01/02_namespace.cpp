#include <iostream>
using std::cout;
using std::endl;

namespace wd{
    int num = 520;
    void love(){
        cout << "宝~ 嘻嘻嘻" << endl;
    }
} // end of namespace wd

void test(){
    std::cout << "baby" << endl;
    std::cout << "I love you" << endl;
}

void test2(){
    cout << "baby" << wd::num << endl;
}

int main()
{
    test();
    test2();
    wd::love();
    return 0;
}

