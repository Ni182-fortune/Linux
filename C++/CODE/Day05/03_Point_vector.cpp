#include <iostream>
#include <vector>
#include <cmath>
using std::cout;
using std::endl;
using std::vector;
using std::sqrt;
class Point{
public:
    double _x;
    double _y;
    Point(int x, int y)
    :_x(x)
    ,_y(y)
    {
        cout << "Point(" << _x << "," << _y << ")" << endl;
    }

    double distance() const{
        return sqrt(_x*_x + _y*_y);
    }
};

void test(){
    std::vector <Point> pt;
    pt.push_back(Point(1, 2)); // 临时对象
    pt.emplace_back(3, 4); // 直接构造
    
    // 方法1：for循环
    cout << "遍历方法1：使用for循环" << endl;
    for(const Point & p : pt){
        cout << "(" << p._x  << "," << p._y << ")" << "距离原点：" << p.distance() << endl;
    }

    // 方法2：使用迭代器
    cout << "遍历方法2：使用迭代器" << endl;
    for(auto it = pt.begin(); it != pt.end(); it++){
        cout << "(" << it->_x  << "," << it->_y << ")" << "距离原点：" << it->distance() << endl;
    }
    
    // 方法3：传统下标索引
    cout << "遍历方法3：使用传统下标索引" << endl;
    for(int i =0; i < pt.size(); i++){
        cout << "(" << pt[i]._x << "," << pt[i]._y << ")" << "距离原点：" << pt[i].distance() << endl; 
    }

}

int main()
{
    test();
    return 0;
}

