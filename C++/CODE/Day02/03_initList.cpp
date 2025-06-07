#include <iostream>
using std::cout;
using std::endl;
class Point{
public:
    void setX(int x){
        _ix = x;
    }
    void setY(int y){
        _iy = y;
    }
private:
    int _ix;
    int _iy;
public:
    Point(int value)
    :_ix(_iy)
    ,_iy(value)
    {
        cout << "Point() << endl" << endl;
    }
    void print(){
        cout << "_ix=" << _ix << "_y=" << _iy << endl;
    }
};
void test(){
    Point pt(3);
    pt.print();
    cout << "Hello world" << endl;
}

int main()
{
    test();
    return 0;
}

