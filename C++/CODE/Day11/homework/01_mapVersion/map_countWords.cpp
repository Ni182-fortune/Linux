#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <cctype>
#include <algorithm>
#include <utility> // 用于swap函数
using namespace std;
using std::cout;
using std::endl;
using std::string;
using std::vector;
using std::ifstream;
using std::ofstream;
struct Record
{
	string _word; // 单词本体
	int _frequency; // 单词出现频率
};

class Dictionary
{
public:
	//......
    void read(const std::string &filename){
        // 打开输入文件
        ifstream inputFile(filename);
        if(!inputFile.is_open()){
            // 判断文件能否正常打开
            cerr << "Error: can't open file" << endl;
            return;
        }
        string line;
        //逐行读取文件内容
        while(getline(inputFile, line)){
            string currentWord; // 存储当前正在构建的单词
            for(char c: line){ // 遍历当前行的每一个字符
                if(isalpha(c)){
                    // 将任意大小写字母转换为小写字母
                    // 并添加到当前正在构建的单词中
                    currentWord += tolower(c);
                }else if(!currentWord.empty()){
                    addWord(currentWord);
                    currentWord.clear(); // 重置当前单词
                }
            }
            // 行末尾可能存在最后一个单词
            if(!currentWord.empty()){
                addWord(currentWord);
            }
        }
        inputFile.close(); // 关闭输入文件
    }

    // 将词典内容存储到指定文件
    void store(const std::string &filename){
        // 在写入文件之前，先对词典进行排序
        sortDict();
        // 打开输出文件
        ofstream dictFile(filename);
        if(!dictFile.is_open()){
            cerr<<"error:could not open"<<filename<<"for writing"<<endl;
            return;
        }

        // 遍历词典中每一个记录，并写入文件
        for(const auto &record: _dict){
            dictFile << record._word << " " << record._frequency << endl;
        }
        dictFile.close();
    }
    
    // 将单词添加到词典中
    // 若已存在则增加其频率；否则新增一个记录
    void addWord(const string &word){
        int index = findWordIndex(word);
        if(index != -1){
            _dict[index]._frequency++;
        }else{
            _dict.push_back({word, 1});
        }
    }
    
    // 在词典中查找指定单词的索引
    int findWordIndex(const string &word){
        for(int i = 0; i < _dict.size(); i++){
            if(_dict[i]._word == word){
                return i;
            }
        }
        return -1;
    }
    // 将单词按照首字母顺序排序
    void sortDict(){
        for(int i = 0; i < _dict.size(); i++){
            for(int j = i + 1; j < _dict.size(); j++){
                if(_dict[i]._word > _dict[j]._word){
                    swap(_dict[i], _dict[j]);
                }
            }
        }
    }
    

private:
    vector<Record> _dict; // 存储单词及其频率的向量
};


void test(){
    Dictionary dict;
    dict.read("./The_Holy_Bible.txt");
    dict.store("./output.txt");
}

int main()
{
    test();
    return 0;
}

