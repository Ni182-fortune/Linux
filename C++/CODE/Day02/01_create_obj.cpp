#include <iostream>
using std::cout;
using std::endl;
class Point{
public:
    Point(){  
    }
    Point(int x, int y){
        cout << "Point(int, int)" << endl;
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
    Point pt2(10, 20);
    pt2.print();
}

int main()
{
    test();
    return 0;
}

