#include <iostream>
#include <string>
#include <memory>
#include <list>

using std::cout;
using std::endl;
using std::string;
using std::unique_ptr;
using std::list;

class Observer
{
public:
    virtual void update(int status) = 0;
    virtual ~Observer(){}
};

class ConcreteObserverA
:public Observer
{
public:
    ConcreteObserverA(const string name)
    :_name(name)
    {}

    virtual void update(int status) override
    {
        cout << "ConcreteObserverA name = "
            << _name << ", status = " 
            << status << endl;
    }

private:
    string _name;
};

class ConcreteObserverB
:public Observer
{
public:
    ConcreteObserverB(const string name)
    :_name(name)
    {}

    virtual void update(int status) override
    {
        cout << "ConcreteObserverB name = "
            << _name << ", status = " 
            << status << endl;
    }

private:
    string _name;
};

class Subject
{
public:  
    virtual void attach(Observer *ob) = 0;
    virtual void detach(Observer *ob) = 0;
    virtual void notify() = 0;
    virtual ~Subject(){}
};

class ConcreteSubject
:public Subject
{
public:
    // 添加观察者
    virtual void attach(Observer *ob) override
    {
        if(ob)
        {
            _oblist.push_back(ob);
        }
    }

    // 删除观察者
    virtual void detach(Observer *ob) override
    {
        if(ob)
        {
            _oblist.remove(ob);
        }
    }

    virtual void notify() override
    {
        for(auto & elem: _oblist)
        {
            // 发通知,更新状态
            elem->update(_status);
        }
    }
    
    void setStatus(int status)
    {
        _status = status; 
    }

private:
    list<Observer *> _oblist;
    int _status;
};

void test(){
    // 创建两个观察者对象
    unique_ptr<Observer> pa(new ConcreteObserverA("lili"));
    unique_ptr<Observer> pb(new ConcreteObserverB("lucy"));
    
    // 创建具体的主题对象
    unique_ptr<ConcreteSubject> psub(new ConcreteSubject());

    // 让观察者与主题之间产生关系
    psub->attach(pa.get());
    psub->attach(pb.get());

    // 主题状态发生改变
    psub->setStatus(10);
    
    // 主题开始发通知
    psub->notify();

    cout << endl << endl;
    // 当某个观察者pb不想关注主题
    psub->detach(pb.get());

    // 主题的状态再次发生改变
    psub->setStatus(200);

    // 主题再去发通知
    psub->notify();

}

int main()
{
    test();
    return 0;
}

