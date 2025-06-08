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
    }
    
    ~Computer(){
        if(_brand){
            delete [] _brand;
            _brand = nullptr;
        }
        cout << "~Computer" << endl;
    }

    void print(){
        cout << "brand:" << _brand << ", price：" << _price << endl; 
    }

private:
    char *_brand;
    float _price;
};

void test(){
    Computer *pc = new Computer("Apple", 12000);
    pc->print();
    Computer pc2("Huawei", 8000);
    pc2.print();
    delete pc;
    pc = nullptr;
}

int main()
{
    test();
    return 0;
}

