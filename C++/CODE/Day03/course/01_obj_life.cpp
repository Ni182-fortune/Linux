#include <cstring>
#include <iostream>
using std::cout;
using std::endl;

class Obj{
public:
    Obj(const char *name)
    :_name(new char[strlen(name) + 1] ())
    {
        strcpy(_name, name);
        cout << "Obj(const char *)" << endl;
    }

    ~Obj(){
        if(_name){
            delete [] _name;
            _name = nullptr;
        }
        cout << "~Obj()" << endl;
    }
    void print(){
        cout << _name << endl;
    }
private:
    char *_name;
};

Obj globalObj("global");
void test(){
    Obj localObj("local");
    static Obj staticObj("static");
    Obj * p = new Obj("heapObj");

    delete p;
    
}

int main()
{
    test();
    return 0;
}

