// 使用函数对象的方式实现set中Point排序
#include <iostream>
#include <set>
#include <math.h>
using std::cout;
using std::endl;
using std::set;
using std::ostream;
template <typename Container>
void display(const Container & con){
    for(auto & elem : con){
        // 此处打印的是Point对象，所以说需要进行输出流运算符重载
        cout << elem << " ";
    }
    cout << endl;
}

class Point{
public:
    Point(int x, int y)
    :_x(x)
    ,_y(y)
    {

    }
    
    double getDistance() const{
        //return sqrt(pow(_x, 2) + pow(_y, 2));
        return hypot(_x, _y);
    }

    int getX() const{
        return _x;
    }

    int getY() const{
        return _y;
    }
    
    friend ostream & operator << (ostream & os, const Point & rhs);
    friend struct ComparePoint;
private:
    int _x;
    int _y;
};

// 输出流运算符重载
ostream & operator << (ostream & os, const Point & rhs){
    os << "(" << rhs.getX() << ", " << rhs.getY() << ")";
    return os;
}

struct ComparePoint{
    bool operator()(const Point& lhs, const Point& rhs) const {
        double dist1 = lhs.getDistance();
        double dist2 = rhs.getDistance();
        if(dist1 != dist2){
            return dist1 < dist2;
        }
        if(lhs.getX() != rhs.getX()){
            return lhs.getX() < rhs.getX();
        }
        return lhs.getY() < rhs.getY();
}

};

void test(){
    set<Point, ComparePoint> sp = {
        Point(-1, 3),
        Point(2, 1),
        Point(1, 4),
        Point(2, 3),
        Point(3, -2)
    };
    display(sp);
    
}

int main()
{
    test();
    return 0;
}

