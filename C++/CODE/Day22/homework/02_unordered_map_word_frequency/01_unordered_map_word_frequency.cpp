#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <unordered_map>
using namespace std;


class Dictionary{
public:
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

    void read(const string & filename){
        // 打开文件输入流(文件->内存)
        ifstream ifs(filename);
        if(!ifs.good()){
            cout << "the file is not found" << endl;
            return;
        }
        string line;
        // 逐行处理
        while(getline(ifs, line)){
            // 从字符串中读取数据
            istringstream iss(line);
            string word;
            while(iss >> word){
                // 判断是否为英文字母
                if(is_word(word)){
                    ++_dict[word];
                }
            }
        }
    }
    
    // 将词频信息输出到文件中显示出来即可
    void store(const string & filename){
        ofstream ofs(filename);
        auto it = _dict.begin();
        while(it != _dict.end()){
            ofs << it->first << " " << it->second << endl; 
            ++it;
        }   
        ofs.close();
    }
private:
    unordered_map<string, int> _dict;
};

void test(){
    Dictionary dict;
    dict.read("The_Holy_Bible.txt");
    dict.store("output.txt");
}

int main(){
    test();
    return 0;
}


