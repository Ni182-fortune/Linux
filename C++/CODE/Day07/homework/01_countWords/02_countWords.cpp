#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>

using namespace std;

class Record{
public:
    Record(string word, int frequency)
    :_word(word)
    ,_frequency(frequency)
    {

    }
    friend class Dictionary;
private:
    string _word;
    int _frequency;
};

class Dictionary{
public:
    Dictionary(int capacity){
        _dict.reserve(capacity);
    }
    
    bool is_word(const string & word){
        auto it = word.begin();
        while(it != word.end()){
            // 若不为英文字母则直接返回false
            if(!isalpha(*it)){
                return false;
            }
            ++it;
        }
        return true;
    }

    void read(const string &filename){
        // 打开文件输入流(文件->内存)
        ifstream ifs(filename);
        if(!ifs.good()){
            cout << "the file is not found" << endl;
            return;
        }
        string line;
        // 逐行处理
        while(getline(ifs, line)){
            istringstream iss(line);
            string word;
            while(iss >> word){
                // 判断是否为英文字母
                if(is_word(word)){
                    size_t i = 0;
                    for(; i < _dict.size(); i++){
                        if(_dict[i]._word == word){
                            ++_dict[i]._frequency;
                            break;
                        }
                    }
                    
                    // 走到这里说明是第一次出现
                    if(i == _dict.size()){
                        _dict.push_back(Record(word, 1));
                    }
                }
            }
        }
    }
    
    // 将词频信息输出到文件中显示出来即可
    void store(const string & filename){
        cout << _dict.size() << endl;
        ofstream ofs(filename);
        auto it = _dict.begin();
        while(it != _dict.end()){
            ofs << it->_word << " " << it->_frequency << endl; 
            ++it;
        }   
        ofs.close();
    }
/*
    void sortDict(){
        for(int i = 0; i < _dict.size(); i++){
            for(int j = i + 1; j < _dict.size(); j++){
                if(_dict[i]._word > _dict[j]._word){
                    swap(_dict[i], _dict[j]);
                }
            }
        }
    }
    */
private:
    vector<Record> _dict;
};

void test(){
    Dictionary dict(1000);
    dict.read("The_Holy_Bible.txt");
    dict.store("output2.txt");
}

int main(){
    test();
    return 0;
}


