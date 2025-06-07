#include <iostream>
using std::cout;
using std::endl;

class Stack{
public:
    Stack(int capacity);
    bool empty();
    bool full();
    void push(int value);
    void pop();
    int top();
    ~Stack();
private:
    int *_data;
    int _capacity;
    int _top;
};

Stack::Stack(int capacity)
:_data(new int[capacity]())
,_capacity(capacity)
,_top(-1)
{
    cout << "Stack(int)" << endl;
}

bool Stack::empty(){
    return (_top == -1);    
}

bool Stack::full(){
    return (_top == _capacity - 1);
}

void Stack::push(int value){
    if(full()){
        cout << "The stack is full" << endl;
        return;
    }
    _data[++_top] = value;
}

void Stack::pop(){
    if(empty()){
        cout << "The stack is empty" << endl;
        return;
    }
    --_top;
}

int Stack::top(){
    return _data[_top];
}

Stack::~Stack(){
    if(_data){
        delete [] _data;
        _data = nullptr;
    }    
}
void test(){
    Stack st(10);
    for(int i = 0; i < 15; i++){
        st.push(i);
    }
    for(int i = 0; i < 10; i++){
        cout << st.top() << endl;
        st.pop();
    }
}


int main()
{
    test();
    return 0;
}

