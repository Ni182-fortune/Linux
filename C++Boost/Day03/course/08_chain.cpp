#include <iostream>
#include <memory>
#include <string>

using std::cout;
using std::endl;
using std::unique_ptr;
using std::string;

class RaiseRequest
{
public:
    RaiseRequest(string name, int salary)
    :_name(name)
    ,_salary(salary)
    {

    }

    string getName()const
    {
        return _name;
    }

    int getSalary() const
    {
        return _salary;
    }
private:
    string _name;
    int _salary;
};

class SalaryApprover
{
public:
    SalaryApprover()
    :_pNextChain(nullptr)
    {

    }

    void setNextChain(SalaryApprover *pNextChain)
    {
        _pNextChain = pNextChain;
    }

    void sentRequestToNextHandler(const RaiseRequest &req)
    {
        if(_pNextChain)
        {
            _pNextChain->processRequest(req);
        }
        else
        {
            cout << req.getName() << "的加薪请求, 加薪: "
                << req.getSalary() << "元无人可以处理!!!"
                << endl;
        }
    }
    
    // 真正的处理函数
    virtual void processRequest(const RaiseRequest &req) = 0;

private:
    SalaryApprover *_pNextChain;
};

class DepartmentManager
:public SalaryApprover 
{
public:
    virtual void processRequest(const RaiseRequest &req) override
    {
        int salary = req.getSalary();
        if(salary < 1000)
        {
            cout << req.getName() << "的加薪请求，加薪： "
                 << salary << "元被部门经理通过了" << endl;
        }
        else 
        {
            sentRequestToNextHandler(req);
        }
    }
        
};

class CTO
:public SalaryApprover 
{
public:
    virtual void processRequest(const RaiseRequest &req) override
    {
        int salary = req.getSalary();
        if(salary > 1000 && salary < 5000)
        {
            cout << req.getName() << "的加薪请求，加薪： "
                 << salary << "元被CTO通过了" << endl;
        }
        else 
        {
            sentRequestToNextHandler(req);
        }
    }
        
};

class GeneralManager
:public SalaryApprover 
{
public:
    virtual void processRequest(const RaiseRequest &req) override
    {
        int salary = req.getSalary();
        if(salary > 5000 && salary < 25000)
        {
            cout << req.getName() << "的加薪请求，加薪： "
                 << salary << "元被总经理通过了" << endl;
        }
        else 
        {
            sentRequestToNextHandler(req);
        }
    }
        
};

void test(){
    // 创建三个领导对象
    unique_ptr<SalaryApprover> pdm(new DepartmentManager());
    unique_ptr<SalaryApprover> pcto(new CTO());
    unique_ptr<SalaryApprover> pgm(new GeneralManager());

    // 创建申请加薪的同事
    RaiseRequest zs("张三", 500);
    RaiseRequest ls("李四", 4000);
    RaiseRequest ww("王五", 20000);
    RaiseRequest sw("十万", 100000);

    // 设置领导之间的关系
    pdm->setNextChain(pcto.get());
    pcto->setNextChain(pgm.get());
    pgm->setNextChain(nullptr);

    // 四个申请者申请加薪
    pdm->processRequest(zs);
    pdm->processRequest(ls);
    pdm->processRequest(ww);
    pdm->processRequest(sw);
}

int main()
{
    test();
    return 0;
}

