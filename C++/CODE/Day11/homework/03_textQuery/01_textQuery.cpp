#include <iostream>
#include <string>
#include <map>
#include <set>
#include <vector>
#include <fstream>
#include <sstream>

using std::cout;
using std::endl;
using std::string;
using std::map;
using std::vector;
using std::set;
using std::ifstream;
using std::istringstream;

class TextQuery{
public:
    // 思路：
    // 1.先构建一个文件输入流对象，绑定需要处理的文件
    // 2.每次读取一行，存入_line中，进一步解析每一个单词
    // 3.针对每一个单词，需要记录当前单词以及出现的次数
    // 4.针对每一个单词，还需要将这个单词出现的行号全部记录下来，存到一个set中
    //
    void readFile(const string & filename){
        ifstream ifs(filename);
        if(!ifs.good()){
            cout << "the file is not found" << endl;
            return;
        }
        string line;
        int lineNumber = 0; // 用于获取当前行号
        while(getline(ifs, line)){
            ++lineNumber;
            _lines.reserve(1000);
            // 将读取到的一行数据存入vector动态数组中
            // 存储原始行
            _lines.push_back(line);
            // 用当前行构造字符串流
            istringstream iss(line);
            string word;
            while(iss >> word){
                _wordLineNumbers[word].insert(lineNumber); // 记录行号
                ++_wordCount[word]; // 增加单词计数
            }
            
        }
    }

    void query(const string & word){
        cout << "--------------------------------" << endl;
        cout << word << "occurs " << _wordCount[word] << "times" << endl;
        for(auto & lineNumber: _wordLineNumbers[word]){
            cout << "(line " << lineNumber << ")" << _lines[lineNumber - 1] << endl;
        }
        cout << "----------------------------------" << endl;
    }
private:
    //存储的是每一行的原始信息
    vector<string> _lines;
    //每个单词出现的行号信息
    map<string, set<int>> _wordLineNumbers;
    //每个单词出现的总次数
    map<string, int> _wordCount;
};

void test(){
    TextQuery tq;
    tq.readFile("china_daily.txt");
    tq.query("stock");
}

int main()
{
    test();
    return 0;
}

