#include <iostream>
using std::cout;
using std::endl;

void test(){
   int *p1 = new int ();
   cout << *p1 << endl;
   *p1 = 200;
   int *p2 = new int(1);
   cout << *p2 << endl;
   delete p1;
   p1 = nullptr;
   delete p2;
   p2 = nullptr;

}

int main()
{
    test();
    return 0;
}

