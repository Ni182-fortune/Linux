#include <math.h>
#include <iostream>
using std::cout;
using std::endl;

class Point{
public:
    Point(float x = 0, float y = 0)
    :_x(x)
    ,_y(y)
    {

    }

    float distance(const Point & rhs)const{
        return sqrt(pow(rhs._x - _x, 2) + pow(rhs._y - _y, 2));
    }
protected:
    float _x;
    float _y;
};

class Color{
public:
    Color(char *c = "black")
    :_color(c)
    {

    }
protected:
    char *_color;
};

class Line : public Point{
public:
    Line(const Point & lhs, const Point & rhs)
    :start(lhs)
    ,end(rhs)
    {

    }

    float length()const{
        return start.distance(end);
    }
private:
    Point start;
    Point end;
};

class Triangle : public Line, public Color{
public:
    Triangle(const Point & lsh, const Point & rhs, float h)
    :Line(lsh ,rhs)
    ,_height(h)
    {

    }

    void getColor(){
        cout << _color << endl;
    }

    double getPerimeter(){
        float base = length();
        // 斜边
        double hypotenuse = sqrt(pow(base, 2) + pow(_height, 2)); 
        return base + _height + hypotenuse;
    }

    double getArea(){
        return (length() * _height / 2.0);
    }

    void print(){
        cout << "Color: " << _color << " Perimeter: " << getPerimeter() << " Area: " << getArea() << endl;
    }
protected:
    float _height;
};

void test(){
    Point pt1(1, 2), pt2(4, 6);
    Triangle tr(pt1, pt2, 10.0f);
    tr.print();
    
}

int main()
{
    test();
    return 0;
}

