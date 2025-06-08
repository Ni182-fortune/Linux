#include <cstring>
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

    ~Point(){
        cout << "~Point()" << endl;
    }

    void print(){
        cout << "(" << _x << "," << _y << ")" << endl;
    }
private:
    int _x;
    int _y;
};

class Computer{
public:
    Computer(const char *brand, float price)
    :_brand(new char[strlen(brand) + 1]())
    ,_price(price)
    {
        strcpy(_brand, brand);
        cout << "Computer(const char, float)" << endl;
    }
    
    Computer(const Computer & rhs)
    :_brand(new char[strlen(rhs._brand) + 1]())
    ,_price(rhs._price)
    {
        strcpy(_brand, rhs._brand);
        cout << "Computer(const Computer &)" << endl;
    }

    ~Computer(){
        if(_brand){
            delete [] _brand;
            _brand = nullptr;
        }
        cout << "~Computer" << endl;
    }

    void print(){
        cout << "brand: " << _brand << "," << "price: " << _price << endl; 
    }
private:
    char *_brand;
    float _price;
};

void test(){
    Point pt(1, 2);
    pt.print();
    Point pt2 = pt;
    pt2.print();
    Computer pc("Apple", 12000);
    pc.print();
    Computer pc2 = pc;
    pc2.print();
}

int main()
{
    test();
    return 0;
}

