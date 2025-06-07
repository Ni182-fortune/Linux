#include <iostream>
using std::cout;
using std::endl;
class Point{
public:
    Point(){
        cout << "Point()" << endl;
        _ix = 0;
        _iy = 0;
    }
    Point(int x, int y = 0){
        _ix = x;
        _iy = y;
    }
    void print(){
        cout << "(" << _ix << "," << _iy << ")" << endl;
    }

private:
    int _ix;
    int _iy;
};
void test(){
    Point pt;
    pt.print();
    Point pt2(1, 2);
    pt2.print();
    Point pt3(10);
    pt3.print();
}

int main()
{
    test();
    return 0;
}

