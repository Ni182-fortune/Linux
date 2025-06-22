#include <iostream>
#include <memory>
#include <vector>
using namespace std;

class Point{
public:
    Point(int x, int y)
    :_x(x)
    ,_y(y)
    {
        cout << "Point(int, int)" << endl;
    }

    ~Point(){
        cout << "~Point()" << endl;
    }
    
    void print() const{
        cout << "(" << _x << "," << _y << ")" << endl;
    }

private:
    int _x;
    int _y;
};

void test(){
    // 创建存放 unique_ptr<Point> 的 vector
    vector<unique_ptr<Point>> points;
    // 向 vector 中添加 Point 对象
    points.push_back(make_unique<Point>(1, 2));
    points.push_back(make_unique<Point>(3, 4));
    points.push_back(make_unique<Point>(5, 6));
    cout << "遍历vector中的Point: " << endl;
    // 1.使用迭代器
    cout << "使用迭代器: " << endl;
    for(const auto & ptr: points){
        ptr->print();
    }

    // 2.使用索引访问
    cout << "使用下标访问：" << endl;
    for(int i = 0; i < points.size(); i++){
        points[i]->print();
    }

}

int main()
{
    test();
    return 0;
}

