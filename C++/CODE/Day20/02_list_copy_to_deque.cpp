#include <iostream>
#include <list>
#include <deque>
using std::cout;
using std::endl;
using std::list;
using std::deque;

template <typename Container>
void display(const Container & con){
    for(auto & elem: con){
        cout << elem  << " ";
    }
    cout << endl;
}

void test(){
    list<int> src_elem = {1, 4, 9, 5, 3, 0, 6};
    cout << endl << "list中的原始数据: ";
    display(src_elem);
    deque<int> odd_elem, even_elem;
    list<int>::iterator it = src_elem.begin();
    for(;it != src_elem.end(); ++it){
        if(*it % 2 == 1){
            odd_elem.emplace_back(*it);
        } else {
            even_elem.emplace_back(*it);
        }
    }
    cout << endl;
    cout << "odd_elem: ";
    display(odd_elem);
    cout << "even_elem: ";
    display(even_elem);
}

int main()
{
    test();
    return 0;
}

