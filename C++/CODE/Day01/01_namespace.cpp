#include <iostream>
using std::cout;
using std::endl;

namespace wd{
    int num = 10;
    const int daysOfweek = 7;
    
    void m1(){
        cout << "wd::m1" << endl;
    }
} // end of namesapce wd


void test(){
    cout << "宝宝真可爱，我好爱" << endl;
}

int main()
{
    test();
    wd::m1();
    return 0;
}

