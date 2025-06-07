#include <cstring>
#include <iostream>
using std::cout;
using std::endl;
class Computer{
public:
    Computer(const char *brand, double price)
    :_brand(new char[strlen(brand) + 1]())
    ,_price(price)
    {
        strcpy(_brand, brand);
    }
    void print(){
        cout << _brand << ":" << _price << endl;
    }
    ~Computer(){
        if(_brand){
            delete [] _brand;
            _brand = nullptr;
        }
        cout << "~Computer()" << endl;
    }
private:
    char *_brand;
    double _price;
};
void test(){
    Computer pc("Huawei", 12000);
    pc.print();
}

int main()
{
    test();
    return 0;
}

