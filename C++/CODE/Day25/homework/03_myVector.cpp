#include <iostream>
#include <algorithm>
#include <memory>

using std::cout;
using std::endl;
using std::uninitialized_copy;

template<typename T> 
class Vector 
{ 
public:     
    Vector();     
    ~Vector();          
    void push_back(const T &value);      
    void pop_back();         
    int size() const;     
    int capacity() const; 
    using iterator = T*;
    iterator begin() const {
        return _start;
    }
    
    iterator end() const {
        return _finish;
    }
private:     
    void reallocate();//重新分配内存,动态扩容要用的 
private:         
    static std::allocator<T> _alloc;          
    T *_start;                 //指向数组中的第一个元素     
    T *_finish;                //指向最后一个实际元素之后的那个元素     
    T *_end_of_storage;        //指向数组本身之后的位置 
};

// 静态数据成员外部初始化
template<typename T>
std::allocator<T> Vector<T>::_alloc;  

// 类外定义
template <typename T>
Vector<T>::Vector()
    :_start(nullptr)
    ,_finish(nullptr)
    ,_end_of_storage(nullptr)
    {

    }

template <typename T>
Vector<T>::~Vector(){
    //将空间上的对象销毁、空间回收
    if(_start){
        while(_start != _finish){
            _alloc.destroy(--_finish);
        }
        _alloc.deallocate(_start, capacity());
    }

}

template <typename T>
void Vector<T>::push_back(const T &value){
    if(_finish == _end_of_storage){
        reallocate();
    } 
    
    if(_finish < _end_of_storage)
    {
        //在尾部进行构建对象
        _alloc.construct(_finish++, value);
    }
}

template <typename T>
void Vector<T>::pop_back(){
    if(size() > 0){
        _alloc.destroy(--_finish);
    }
}

template <typename T>
int Vector<T>::size() const{
    return _finish - _start;
}

template <typename T>
int Vector<T>::capacity() const{
    return _end_of_storage - _start;
}

template <typename T>
void Vector<T>::reallocate(){
    // 1.申请新空间
    size_t oldCapacity = size();
    size_t newCapacity = oldCapacity == 0 ? 1 : oldCapacity * 2;
    T *new_start = _alloc.allocate(newCapacity);
    
    
    if(_start){
        // 2.将旧空间元素拷贝到新空间
        uninitialized_copy(_start, _finish, new_start);

        // 3.销毁旧空间上的对象,并回收旧空间
        while(_start != _finish){
            _alloc.destroy(--_finish);
        }
        _alloc.deallocate(_start, oldCapacity);
    }

    // 4.将旧指针指向新指针
    _start = new_start;
    _finish = new_start + oldCapacity;
    _end_of_storage = new_start + newCapacity;
}

template<typename T>
void printVector(const Vector<T> &vec){
    cout << "size() = " << vec.size() << endl
        << "capacity() = " << vec.capacity() << endl;
}

void test(){
    Vector<int> vec;
    printVector(vec);

    cout << endl;
    vec.push_back(1);
    printVector(vec);

    cout << endl;
    vec.push_back(2);
    printVector(vec);

    cout << endl;
    vec.push_back(3);
    printVector(vec);

    cout << endl;
    vec.push_back(4);
    printVector(vec);

    cout << endl;
    vec.push_back(5);
    printVector(vec);

    for(auto &elem : vec)
    {
        cout << elem << "  ";
    }
    cout << endl;
}

int main()
{
    test();
    return 0;
}

