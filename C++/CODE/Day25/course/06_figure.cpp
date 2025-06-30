#include <iostream>
#include <math.h>

using std::cout;
using std::endl;

// 抽象类
class Figure{
public:
    virtual void display() const = 0;

    virtual double area() const = 0;
};

class Rectangle : public Figure{
public:
    Rectangle(double len = 0, double width = 0)
    : _length(len)
    , _width(width)
    {
        cout << "Rectangle(double = 0, double = 0)" << endl;
    }

    void display() const override{
        cout << "Rectangle";
    }

    double area() const override{
        return _length * _width;
    }

    ~Rectangle()
    {
        cout << "~Rectangle()" << endl;
    }

private: 
    double _length;
    double _width;
};

class Circle : public Figure{
public:
    explicit //禁止隐式类型转换 
    Circle(double radius = 0)
    : _radius(radius)
    {
        cout << "Circle(double = 0)" << endl;
    }

    void display() const override
    {
        cout << "Circle";
    }

    double area() const override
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

class Triangle: public Figure{
public:
    Triangle(double a = 0, double b = 0, double c = 0)
    : _a(a)
    , _b(b)
    , _c(c)
    {
        cout << "Triangle(double = 0, double = 0, double = 0)" << endl;
    }

    void display() const override
    {
        cout << "Triangle" ;
    }

    double area() const override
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

void func(const Figure &ref){
    ref.display();
    cout << "'s 的面积 " << ref.area() << endl;
}

void test(){
    Rectangle rec(10, 20);
    Circle cir(10);
    Triangle tri(3, 4, 5);

    func(rec);
    func(cir);
    func(tri);

}


int main()
{
    test();
    return 0;
}

