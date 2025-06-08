#include <iostream>
using std::cout;
using std::endl;

class Point{
public:
    Point(int x, int y)
    :_x(x)
    ,_y(y)
    {
        cout << "Point(int, int)" << endl;
    }

    Point(const Point & rhs)
    :_x(rhs._x)
    ,_y(rhs._y)
    {
        cout << "Point(const Point &)" << endl;
    }

    Point & operator = (const Point & rhs){
        _x = rhs._x;
        _y = rhs._y;
        cout << "Point & operstor = (const Point &)" << endl;
        return *this;
    }

    void print(){
        cout << _x << "," << _y << endl;
    }

    ~Point(){
        cout << "~Point()" << endl;
    }
private:
    int _x;
    int _y;
};

void test(){
    Point pt1(1, 2), pt2(3, 4);
    pt1.print();
    pt2.print();
    pt1 = pt2;
    pt1.print();
    pt2.print();
    cout << "====================" << endl;
    Point pt(2, 4);
    pt.print();
    Point pt3(1, 5);
    pt3.print();
}

int main()
{
    test();
    return 0;
}

