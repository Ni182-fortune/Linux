#include <iostream>
using std::cout;
using std::endl;

class Point{
public:
    // 构造函数
    Point(int x, int y)
    :_x(x)
    ,_y(y)
    {
        cout << "Point(int, int)" << endl; 
    }

    Point(){
        _x = 0;
        _y = 0;
    }
    
    void print(){
        cout << _x << "," << _y << endl;
    }
private:
    int _x;
    int _y;
};


void test(){
    Point pt;
    pt.print();
    Point pt2(1, 2);
    pt2.print();
}

int main()
{
    test();
    return 0;
}

