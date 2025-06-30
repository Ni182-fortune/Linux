#include <iostream>
#include <memory>

using std::cout;
using std::endl;
using std::allocator;

template<typename T>
class Vector{
public:
    Vector()
    :_start(0)
    ,_finish(0)
    ,_end_of_storage(0)
    {

    }
    
    ~Vector(){
        if(_start){
            delete _start;
            _start = nullptr;
        }
        if(_finish){
            delete _finish;
            _finish = nullptr;
        }
        if(_end_of_storage){
            delete _end_of_storage;
            _end_of_storage = nullptr;
        }

    }
    void push_back(const T &){

    }
    void pop_back();
    int size();
    int capacity();

private:
    // 重新分配内存,动态扩容要用
    void reallocate(); 
private:
    static allocator<T> _alloc;
    T *_start; // 指向数组中的第一个元素
    T *_finish; // 指向最后一个实际元素之后的那个元素
    T *_end_of_storage; // 指向数组本身之后的位置
};

void test(){
    
}

int main()
{
    test();
    return 0;
}

