#include <string>
#include <iostream>
#include <math.h>
#define PI 3.14
using std::cout;
using std::endl;
using std::string;

class Figure{
public:
    virtual string getName() const = 0;
    virtual double getArea() const = 0;
};

void display(Figure & fig){
    cout << fig.getName() 
        << "的面积是："
        << fig.getArea() << endl;
}

class Rectangle : public Figure{
public:
    Rectangle(double length, double width)
    :_length(length)
    ,_width(width)
    {

    }

    string getName() const override{
        return "矩形";
    }
    
    double getArea() const override{
        return _length * _width;
    }

private:
    double _length;
    double _width;

};

class Circle : public Figure{
public:
    Circle(double radius)
    :_radius(radius)
    {
        
    }

    string getName() const override{
        return "圆形";
    }
    double getArea() const override{
        return PI*_radius*_radius;
    }

private:
    double _radius;
};

class Triangle : public Figure{
public:
    Triangle(double a, double b, double c)
    :_a(a)
    ,_b(b)
    ,_c(c)
    {
        
    }

    string getName() const override{
        return "三角形";
    }

    double getArea() const override{
        double p = (_a + _b + _c) / 2;
        return sqrt(p * (p - _a) * (p - _b) * (p - _c));
    }


private:
    double _a, _b, _c; // 三角形三边长
};

void test(){
    Rectangle r(10, 20);
    Circle c(15);
    Triangle t(3, 4, 5);
    display(r);
    display(c);
    display(t);
}

int main()
{
    test();
    return 0;
}

