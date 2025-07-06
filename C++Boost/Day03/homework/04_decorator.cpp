#include <iostream>
#include <memory>

using std::cout;
using std::endl;
using std::unique_ptr;

// 抽象组件基类
class Component
{
public:
    virtual void operation()  = 0;
    virtual ~Component(){}
};

// 具体组件派生类
class ConcreteComponent
:public Component
{
public:
    virtual void operation() override
    {
        cout << "ConcreteComponent::operation()" << endl;
    }
    
};

// 抽象装饰类, 继承了抽象组件基类
class Decorator
:public Component
{
public:
    virtual void operation() override
    {
        if(_pcom)
        {
            _pcom->operation(); // 多态
        }
    }
    
    void setComponent(Component *pcom)
    {
        _pcom = pcom;
    }

private:
    Component *_pcom;
};

// 具体装饰器派生类A
class ConcreteDecoratorA
:public Decorator
{
public:
    ConcreteDecoratorA()
    {
        cout << "ConcreteDecoratorA::operation()" << endl;
    }

    virtual void operation() override
    {
        Decorator::operation(); //显示调用基类中的operation操作
        addBehavior();
    }

    void addBehavior()
    {
        cout << "具体的装饰器A的行为"  << endl;
    }

    ~ConcreteDecoratorA()
    {
        cout << "~ConcreteDecoratorA()" << endl;
    }

};

// 具体装饰器派生类B
class ConcreteDecoratorB
:public Decorator
{
public:
    ConcreteDecoratorB()
    {
        cout << "ConcreteDecoratorB::operation()" << endl;
    }

    virtual void operation() override
    {
        Decorator::operation(); //显示调用基类中的operation操作
        addBehavior();
    }

    void addBehavior()
    {
        cout << "具体的装饰器B的行为"  << endl;
    }

    ~ConcreteDecoratorB()
    {
        cout << "~ConcreteDecoratorB()" << endl;
    }

};
void test(){
    //创建两个具体的装饰器对象
    unique_ptr<Decorator> pda(new ConcreteDecoratorA());
    unique_ptr<Decorator> pdb(new ConcreteDecoratorB());

    //创建具体的组件对象
    unique_ptr<Component> pcom(new ConcreteComponent());
    
    pda->setComponent(pcom.get());
    pdb->setComponent(pda.get());

    pdb->operation();
    
}

int main()
{
    test();
    return 0;
}

