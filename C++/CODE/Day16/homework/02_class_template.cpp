#include <iostream>
#include <vector>
#include <string>
using std::cout;
using std::endl;
using std::vector;
using std::string;

template <class T>
class Stack{
public:
    // 执行入栈操作
    void push(const T & data){
        elements.push_back(data);
    }

    // 执行出栈操作
    void pop(){
        if(elements.empty()){
            cout << "The static is empty now" << endl;
        }
        // pop_back(): removes the last element
        elements.pop_back(); 
    } 

    // 获取栈顶元素
    T & top(){
        // return elements.end(); // 不知道可不可行
        return elements.back();
    }

    // 判断栈是否为空
    bool isempty() const{
        return elements.empty();
    }

    // 获取栈中元素数量
    size_t size() const{
        return elements.size();
    }
private:
    vector<T> elements;

};

void test(){
    cout << "测试int类型的栈" << endl;
    Stack<int> intStack;
    intStack.push(1);
    intStack.push(2);
    intStack.push(3);
    intStack.push(4);
    intStack.push(5);
    cout << "执行入栈操作后：" << endl;
    cout << "int stack size: " << intStack.size() << endl;
    cout << "Top element: " << intStack.top() << endl;
    intStack.pop();
    cout << "执行一次出栈操作后：" << endl;
    cout << "int stack size: " << intStack.size() << endl;
    cout << "Top element: " << intStack.top() << endl;

    cout << "----------------------------------" << endl;
    cout << "测试string类型的栈" << endl;
    Stack<string> stringStack;
    stringStack.push("hello");
    stringStack.push("world"); 
    cout << "执行入栈操作后：" << endl;
    cout << "string stack size: " << stringStack.size() << endl;
    cout << "Top element: " << stringStack.top() << endl;
    stringStack.pop();
    cout << "执行一次出栈操作后：" << endl;
    cout << "string stack size: " << stringStack.size() << endl;
    cout << "Top element: " << stringStack.top() << endl;
    cout << "--------------------------------" << endl;
    cout << "测试double类型的栈" << endl;
    Stack<double> doubleStack;
    doubleStack.push(3.6);
    cout << "执行入栈操作后：" << endl;
    cout << "判断栈空: " << doubleStack.isempty() << endl;
    cout << "double stack size: " << doubleStack.size() << endl;
    cout << "Top element: " << intStack.top() << endl;
    doubleStack.pop();
    cout << "执行一次出栈操作后：" << endl;
    cout << "判断栈空: " << doubleStack.isempty() << endl;
    

}

int main()
{
    test();
    return 0;
}

