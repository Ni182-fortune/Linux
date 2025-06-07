#include <string.h>
#include <iostream>
#include <cstdlib>
using std::cout;
using std::endl;

class Computer{
public:
    Computer(const char *brand, float price)
    :_brand(new char[strlen(brand) + 1]())
    ,_price(price)
    {
        strcpy(_brand, brand);
        cout << "Computer(const char *brand, float price)" << endl;
    }

    void * operator new(size_t size){
        cout << "operator new " << size << endl;
        return malloc(size);
    }
    void operator delete(void *p){
        cout << "operator delete" << endl;
        free(p);
    }
    
    void destroy(){
        delete this;
    }

    void print(){
        cout << "brand:" << _brand << "," << "price" << _price << endl;
    }
private:
    char *_brand;
    float _price;
    ~Computer(){
        if(_brand){
            delete [] _brand;
            _brand = nullptr; 
        }
        cout << "~Computer()" << endl;
    }
};

void test(){
//    Computer pc("Apple", 12000);
    Computer *pc2 = new Computer("Huawei", 8000);
    pc2->destroy();
}

int main()
{
    test();
    return 0;
}

