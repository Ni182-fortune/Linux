/* 编写一个圆柱体类Cylinder，它继承于上面的Circle类，还拥有：
 * ① 1个成员变量，圆柱体的高；
 * ② 构造方法Cylinder (double r, double h) //创建Circle对象时将半径初始化为r
 * ③ 成员方法double getVolume( ) //获取圆柱体的体积
 * void showVolume( ) //将圆柱体的体积输出到屏幕
 * 编写应用程序，创建类的对象分别设置圆的半径、圆柱体的高
 * 计算并分别显示圆半径、圆面积、圆周长，圆柱体的体积。
 */
#include <iostream>
#include <math.h>
#define Pi 3.1415926
using std::cout;
using std::endl;

class Circle{
public:
    Circle()
    :_radius(0)
    {

    }

    Circle(double r)
    :_radius(r)
    {

    }

    double getArea(){
        return Pi * pow(_radius, 2);
    }

    double getPerimeter(){
        return 2 * Pi* _radius;
    }
    double getRadius(){
        return _radius;
    }
    void show(){
        cout << "Radius: " <<  _radius << " Area: " << getArea() << " Perimeter: " << getPerimeter() << endl;
    }
private:
    double _radius;
};

class Cylinder : public Circle{
    public:
        Cylinder(double r, double h)
        :Circle(r)
        ,_height(h)
        {

        }
        
        // 获取圆柱体的体积
        double getVolume(){
            return getArea() * _height;
        }

        void showVolume(){
            cout << "CylinderVolume: " <<getVolume() << endl;
        }

        void showAll(){
            cout << "Radius: " << getRadius() << " Height: " << _height
                << " CircleArea: " << getArea() << " CirclePerimeter: " << getPerimeter()
                << " ClinderVolume: " << getVolume() << endl; 
        }
    private:
        double _height;
};

void test(){
    Cylinder cl(5, 10);
    cl.showVolume();
    cl.showAll();
}

int main()
{
    test();
    return 0;
}

