#include <iostream>
#include <string>
#include <list>
using std::cout;
using std::endl;
using std::list;
using std::string;
using std::getline;


class Student{
public:
    string _name;
    float _Chinese;
    float _Math;
    float _English;
    float _total;
    
    Student(string name, float Chinese, float Math, float English)
    :_name(name)
    ,_Chinese(Chinese)
    ,_Math(Math)
    ,_English(English)
    ,_total(Chinese + Math + English)
    {
        //cout << "Student(string, float, float, float)" << endl;
    }
    
    void print(){
        cout << "name: " <<_name 
            << "\tChinese_grade: " << _Chinese 
            << "\tMath_grade: " << _Math
            << "\tEnglish_grade: " << _English
            << "\ttotalGrade: " << _total << endl;
    }
};

bool compare(const Student &a, const Student &b){
    if(a._total != b._total){
        return a._total > b._total;
    }
    return a._Chinese > b._Chinese;
}

void test(){
    Student s1("zs", 92.5, 90, 93);
    Student s2("ls", 94, 89, 94.5);
    Student s3("ww", 93, 95, 89.5);
    Student s4("ni", 91, 93, 92);
    Student s5("lili", 95, 97, 98.5);
    list<Student> stu_list;
    stu_list.push_back(s1);
    stu_list.push_back(s2);
    stu_list.push_back(s3);
    stu_list.push_back(s4);
    stu_list.push_back(s5);

    cout << "排序前: " << endl;
    for(auto & elem: stu_list){
        elem.print();
    }
    cout << endl;
    stu_list.sort(compare);
    cout << "排序后: " << endl;
    for(auto & elem: stu_list){
        elem.print();
    }
}

int main()
{
    test();
    return 0;
}

