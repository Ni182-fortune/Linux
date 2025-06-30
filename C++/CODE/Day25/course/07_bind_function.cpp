#include <iostream>
#include <math.h>
#include <functional>

using std::cout;
using std::endl;
using std::bind;
using std::function;

//面向对象的思想：抽象类（纯虚函数） + 继承
//基于对象的思想：std::bind + std::function

class Figure{
public:
    using DisplayCallback = function<void()>;
    using AreaCallback = function<double()>;
    
    DisplayCallback _displayCallback;
    AreaCallback _areaCallback;

    //给数据成员设置值（赋值）
    //知道传递给setXXXX的是右值，可以使用右值引用cb进行接收
    void setDisplayCallback(DisplayCallback && cb)
    {
        _displayCallback = std::move(cb);
    }

    void setAreaCallback(AreaCallback && cb)
    {
        _areaCallback = std::move(cb);
    }

    void handleDisplayCallback() const 
    {
        if(_displayCallback){
            _displayCallback();
        }
    }

    double handleAreaCallback() const 
    {
        if(_areaCallback){
            return _areaCallback();
        } else {
            return 0.0;
        }
    }

};

class Rectangle
{
public:
    Rectangle(double len = 0, double width = 0)
    : _len(len)
    , _width(width)
    {
        cout << "Rectangle(double = 0, double = 0)" << endl;
    }

    void display(int x) const
    {
        cout << "Rectangle";
    }

    double area() const
    {
        return _len * _width;
    }

    ~Rectangle()
    {
        cout << "~Rectangle()" << endl;
    }

private:
    double _len;
    double _width;

};

class Circle
{
public:
    explicit
    Circle(double radius = 0)
    : _radius(radius)
    {
        cout << "Circle(double = 0)" << endl;
    }

    void print() const
    {
        cout << "Circle";
    }

    double printArea() const 
    {
        return 3.14 * _radius * _radius;
    }

    ~Circle()
    {
        cout << "~Circle()" << endl;
    }
private:
    double _radius;
};

class Triangle
{
public:
    Triangle(double a = 0, double b = 0, double c = 0)
    : _a(a)
    , _b(b)
    , _c(c)
    {
        cout << "Triangle(double = 0, double = 0, double = 0)" << endl;
    }

    void show() const 
    {
        cout << "Triangle" ;
    }

    double showArea() const 
    {
        double tmp = (_a + _b + _c)/2;
        return sqrt(tmp * (tmp - _a) * (tmp - _b) * (tmp -_c));
    }

    ~Triangle()
    {
        cout <<"~Triangle()" << endl;
    }
private:
    double _a;
    double _b;
    double _c;
};

void func(const Figure &ref)
{
    ref.handleDisplayCallback();
    cout << "s 的面积 " << ref.handleAreaCallback() << endl;
}

void test(){
    Rectangle rec(10, 20);
    Circle cir(10);
    Triangle tri(3, 4, 5);

    Figure fig;
    function<void()> f = bind(&Rectangle::display, &rec, 100);
    fig.setDisplayCallback(std::move(f));
    fig.setAreaCallback(bind(&Rectangle::area, &rec));
    func(fig);

    fig.setDisplayCallback(bind(&Circle::print, &cir));
    fig.setAreaCallback(bind(&Circle::printArea, &cir));
    func(fig);

    fig.setDisplayCallback(bind(&Triangle::show, &tri));
    fig.setAreaCallback(bind(&Triangle::showArea, &tri));
    func(fig);


}

int main()
{
    test();
    return 0;
}

