#include <iostream>
#include <memory>
#include <utility> // for std::move()
using std::cout;
using std::endl;
using std::allocator;

template<typename T>
class Vector{
public:
    Vector()
    :_start(nullptr)
    ,_finish(nullptr)
    ,_end_of_storage(nullptr)
    {

    }
    
    ~Vector(){
        clear();
        _alloc.deallocate(_start, capacity());
        
    }
    void push_back(const T &value){
        if(_finish == _end_of_storage){
            reallocate();
        }
        _alloc.construct(_finish++, value);

    }
    void pop_back(){
        if(_finish > _start){
            --_finish;
            _alloc.destroy(_finish);
        }
    }
    int size(){
        return _finish - _start;
    }

    int capacity(){
        return _end_of_storage - _start;
    }

    void clear(){
        for(T *p = _start; p != _finish; ++p){
            _alloc.destroy(p);
        }
        _finish = _start;
    }
    
    void print(){
        cout << "size() = " << size() << endl
            << "capacity() = " << capacity() << endl;
    }

private:
    // 重新分配内存,动态扩容要用
    void reallocate(){
        // 1.先创建新的空间
        size_t oldCapacity = capacity();
        size_t newCapacity = oldCapacity == 0 ? 1 : oldCapacity * 2;
        T *new_start = _alloc.allocate(newCapacity);
        T *new_finish = new_start;

        // 2.将旧空间里的内容拷贝到新空间
        for(T *p = _start; p != _finish; ++p){
            _alloc.construct(new_finish++, std::move(*p));
        }
        // 3.释放旧空间对象并回收旧空间
        clear();
        _alloc.deallocate(_start, oldCapacity);

    

        // 4.将旧指针指向新指针
        _start = new_start;
        _finish = new_finish;
        _end_of_storage = new_start + newCapacity;
    
    }
        

private:
    static allocator<T> _alloc;
    T *_start; // 指向数组中的第一个元素
    T *_finish; // 指向最后一个实际元素之后的那个元素
    T *_end_of_storage; // 指向数组本身之后的位置
};

template <typename T>
allocator<T> Vector<T>::_alloc;

void test(){
    Vector<int> vec;
    vec.print();
    
    cout << endl;
    vec.push_back(1);
    vec.print();

    cout << endl;
    vec.push_back(2);
    vec.print();
    
    cout << endl;
    vec.push_back(3);
    vec.print();

    cout << endl;
    vec.push_back(4);
    vec.print();

    cout << endl;
    vec.push_back(5);
    vec.print();

    cout << endl;
    vec.pop_back();
    vec.print();


}

int main()
{
    test();
    return 0;
}

