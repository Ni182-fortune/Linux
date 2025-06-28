#include <iostream>
#include <fstream> 
#include <sstream> // istringstream 从字符串读取数据
#include <unordered_map>
#include <string>

using std::cout;
using std::cerr;
using std::endl;
using std::ifstream; // 从文件读取数据ifstream
using std::istringstream; // istringstream 从字符串读取数据
using std::unordered_map;
using std::string;

// 读取规则文件，构建单词映射表
class TransWord{
public:
    void buildMap(const string &filename){
        ifstream ifs(filename);
        if(ifs.fail()){
            cerr << "open file " << filename << " failed" << endl; 
            return;
        }
        string key;
        string line;
        // 关键点和难点
        // 从文件流ifs中读取一个单词(以空格/换行分隔)给key
        while(ifs >> key, getline(ifs, line)){
            if(line.size() > 1){
                // substr()函数是获取其子串
                _um[key] = line.substr(1);
            }
        }

        ifs.close();
    }

    void trans(const string &filename){
        // 1.判断文件打开状态
        ifstream ifs(filename);
        if(ifs.fail()){
            cerr << "open file " << filename << " failed" << endl;
            return;
        }

        // 文件打开成功后逐行读取
        string line;
        while(getline(ifs, line)){
            // 再进行逐个单词的读取
            istringstream iss(line);
            string word;
            while(iss >> word){
                // 再判断一下有没有被替换,没有被替换的直接打印出来,被替换过的就打印替换后的内容
                auto it = _um.find(word);
                if(it != _um.end()){
                    cout << it->second;
                } else {
                    cout << word;
                }
                cout << " ";
            }
            cout << endl;
        }
        ifs.close();
    }
private:
    unordered_map<string, string> _um; // 存放key与value
};

void test(){
    TransWord tw;
    tw.buildMap("map.txt");
    tw.trans("file.txt");
}

int main()
{
    test();
    return 0;
}

