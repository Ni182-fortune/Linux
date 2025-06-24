#include <iostream>
#include <string.h>
#include <vector>
#include <deque>
#include <algorithm> // for sort
#include <string>
using std::cout;
using std::endl;
using std::vector;
using std::deque;
using std::sort;

template <typename Container>
void display(Container &con){
    for(auto & elem: con){
        cout << elem._name << ":" << elem._score << endl;
    } 
}

class Person{
public:
    Person(const char *name, float score = 0)
    :_name(new char[strlen(name) + 1]())
    ,_score(score)
    {   
        cout << "Person()" << endl;
        strcpy(_name, name);
    }
    template <typename Container>
    friend void display(Container & con);
    
    Person(const Person & rhs)
    :_name(new char[strlen(rhs._name) + 1]())
    ,_score(rhs._score)
    {
        cout << "Person(const Person &)" << endl;
        strcpy(_name, rhs._name);
    }

    Person & operator = (const Person & rhs){
        if(this != &rhs){
            delete [] _name;
            _name = new char[strlen(rhs._name) + 1]();
            strcpy(_name, rhs._name);
            _score = rhs._score;
        }
        return *this;
    }

    ~Person(){
        cout << "~Person()" << endl;
        if(_name){
            delete [] _name;
            _name = nullptr;
        }
    }
private:
    char *_name;
    float _score;
};



void test(){
    deque<float> score[5];
    score[0] = {88, 92, 86, 93, 87, 95, 83, 80, 99, 98};
    score[1] = {88, 92, 86, 93, 87, 95, 83, 80, 99, 97};
    score[2] = {88, 92, 86, 93, 87, 95, 83, 80, 99, 96};
    score[3] = {88, 92, 86, 93, 87, 95, 83, 80, 99, 94};
    score[4] = {88, 92, 86, 93, 87, 95, 83, 80, 99, 91};
    
    for(int i = 0; i < 5; i++){
        sort(score[i].begin(), score[i].end());
    }

    for(int i = 0; i < 5; i++){
        for(auto & elem: score[i]){
            cout << elem << " ";
        }
        cout << endl;
    }


    vector<Person> vec;
    vec.reserve(6);
    for(int i = 0; i < 5; i++){
        float total = 0;
        for(int j = 1; j < 9; j++){
            total += score[i][j];
        }
        const char* names[] = {"A", "B", "C", "D", "E"};
        vec.emplace_back(names[i], total / 8);  // 安全且高效
    }
#if 0
    vec.push_back(Person("A"));
    vec.push_back(Person("B"));
    vec.push_back(Person("C"));
    vec.push_back(Person("D"));
    vec.push_back(Person("E"));
#endif
    display(vec);
     

}

int main()
{
    test();
    return 0;
}

