#include <string.h>
#include <iostream>
#include <vector>
using namespace std;

class Person{
public:
    // 构造函数
    Person(const char *name, int age)
    :_name(new char[strlen(name) + 1]())
    ,_age(age)
    {
        strcpy(_name,name);
    }
    
    // 拷贝构造函数
    Person(const Person & rhs)
    :_name(new char[strlen(rhs._name) + 1]())
    ,_age(rhs._age)
    {
        strcpy(_name, rhs._name);
    }

    // 赋值运算符函数
    Person & operator=(const Person & rhs){
        if(this != &rhs){
            char *temp = new char[strlen(rhs._name) + 1]();
            strcpy(temp, rhs._name);
            delete [] _name;
            _name = temp;
            _age = rhs._age;
        }
        return *this;
    }
    virtual ~Person(){
        if(_name){
            delete [] _name;
        }
    }
    virtual void display() const{
        cout << "name: " << _name << " age: " << _age << endl;
    }

protected:
    char *_name; // 记录姓名
    int _age; // 记录年纪
};

class Employee : public Person{
public:
    // 构造函数
    Employee(const char *name, int age, const char *department, float salary)
    :Person(name, age)
    ,_department(new char[strlen(department) + 1]())
    ,_salary(salary)
    {
        strcpy(_department, department);
        _count++;
    }

    // 拷贝构造函数
    Employee(const Employee & rhs)
    :Person(rhs)
    ,_department(new char[strlen(rhs._department) + 1] ())
    ,_salary(rhs._salary)
    {
        strcpy(_department, rhs._department);
        _count++;
    }

    // 析构函数
    ~Employee(){
        if(_department){
            delete [] _department;
            _count--; // 职工人数减1
        }
    }

    // 赋值运算符函数
    Employee & operator=(const Employee & rhs){
        if(this != &rhs){
            // 调用基类默认的赋值运算符函数
            Person::operator=(rhs);
            char *temp = new char[strlen(rhs._department) + 1]();
            strcpy(temp, rhs._department);
            delete [] _department;
            _department = temp;
            _salary = rhs._salary;
        }
        return *this;
    }
    
    void display() const override{
        cout << "name: " << _name 
            << " age: " << _age
            << " department: " << _department
            << " salary: " << _salary << endl;
    }

    // 静态函数：获取当前职工人数
    static int getCount(){
        return _count;
    }

    // 静态函数：用于计算员工平均工资
    static float getAverageSalary(const vector<Employee> & employees){
        if(employees.empty()){
            return 0.0;
        }
        float total = 0.0;
        for(const auto & ele: employees){
            total += ele._salary;
        }
        return total / employees.size();
    }
private:
    char *_department; // 记录部门
    float _salary; // 记录薪水
    static int _count; // 静态变量，用于记录职工人数
};

// 初始化静态变量_count
int Employee::_count = 0;

void test(){
    Employee e1("zs", 25, "technology", 8000.0);
    Employee e2("ls", 30, "sale", 10000.0);
    Employee e3 = e1;
    cout << "当前职工人数: " << Employee::getCount() << endl;
    {
        Employee e4("ww", 28, "finance", 12000.0);
        cout << "当前职工人数（临时作用域内）: " << Employee::getCount() << endl;
    }
    cout << "当前职工人数: " << Employee::getCount() << endl;
    // 计算平均工资
    vector<Employee> employees = {e1 ,e2, e3};
    cout << "average salary: " << Employee::getAverageSalary(employees) << endl;


}
int main()
{
    test();
    return 0;
}

