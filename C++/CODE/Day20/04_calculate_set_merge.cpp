#include <iostream>
#include <list>
using std::cin;
using std::cout;
using std::endl;
using std::list;

template <typename Container>
void display(const Container & con){
    for(auto & elem: con){
        cout << elem << " ";
    }
    cout << endl;
}

void test(){
    int count_A, count_B;
    cin >> count_A;
    cin >> count_B;
    //cout << count_A << " " << count_B << endl;
    list<int> list_A; 
    list<int> list_B;
    for(int i = 0; i < count_A; i++){
        int temp;
        cin >> temp;
        list_A.emplace_back(temp);
    }
    for(int j = 0; j < count_B; j++){
        int temp;
        cin >> temp;
        list_B.emplace_back(temp);
    }
    cout << endl;
    list_A.sort();
    list_B.sort();
    //display(list_A);
    //display(list_B);
    list_A.merge(list_B);
    //cout << endl;
    //display(list_A);
    list_A.unique();
    //cout << endl;
    display(list_A);

}

int main()
{
    test();
    return 0;
}

