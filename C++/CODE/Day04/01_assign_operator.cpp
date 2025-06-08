#include <cstring>
#include <iostream>
using std::cout;
using std::endl;

class Computer{
public:
    Computer(const char *brand, float price)
    :_brand(new char[strlen(brand) + 1] ())
    ,_price(price)
    {
        strcpy(_brand, brand);
        cout << "Computer(const char*, float)" << endl;
    }

    Computer(const Computer & rhs)
    :_brand(new char[strlen(rhs._brand) + 1]())
    ,_price(rhs._price)
    {
        strcpy(_brand, rhs._brand);
        cout << "Computer(const Computer &)" << endl;
    }

    Computer & operator = (const Computer & rhs){
        cout << "Computer & operator = (const Computer &)" << endl;
        if(&rhs != this){
            delete [] _brand;
            _brand = new char[strlen(rhs._brand) + 1]();
            strcpy(_brand, rhs._brand);
            _price = rhs._price;
        }
        return *this;      
    }

    ~Computer(){
        if(_brand){
            delete [] _brand;
            _brand = nullptr;
        }
        cout << "~Computer()" << endl;
    }

    void print(){
        cout << "brand: " << _brand << "," << "price: " << _price << endl;
    }

private:
    char *_brand;
    float _price;
};

void test(){
    Computer c1("Apple", 12000), c2("Huawei", 8000);
    c1 = c2;
    c1.operator=(c2);
    c1.print();
    c2.print();
    cout << "===================" << endl;
    Computer c3("Apple", 12000), c4("Huawei", 8000);
    c3 = c3;
    c3.print();
    cout << "===================" << endl;


}

int main()
{
    test();
    return 0;
}

