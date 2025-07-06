#include <iostream>
#include <memory>

using std::cout;
using std::endl;
using std::unique_ptr;

class Strategy
{
public:
    virtual void execute() = 0;
    virtual ~Strategy(){}
};

class ConcreteStrategyA
:public Strategy
{
public:
    virtual void execute() override 
    {
        cout << "ConcreteStrategyA的策略" << endl;
    }

};

class ConcreteStrategyB
:public Strategy
{
public:
    virtual void execute() override 
    {
        cout << "ConcreteStrategyB的策略" << endl;
    }

};

class Context
{
public:
    // 设定策略
    void setStrategy(Strategy *pstr)
    {
        _pstr = pstr;
    }
    
    void executeStrategy()
    {
        if(_pstr)
        {
            _pstr->execute();
        }
    }

private:
    Strategy *_pstr;
};

void test(){
    // 创建两个策略对象
    unique_ptr<Strategy> pa(new ConcreteStrategyA());
    unique_ptr<Strategy> pb(new ConcreteStrategyB());

    unique_ptr<Context> ptx(new Context());

    // 此时使用策略A
    ptx->setStrategy(pa.get());
    ptx->executeStrategy();

    // 将策略A改为策略B
    ptx->setStrategy(pb.get());
    ptx->executeStrategy();
}

int main()
{
    test();
    return 0;
}

