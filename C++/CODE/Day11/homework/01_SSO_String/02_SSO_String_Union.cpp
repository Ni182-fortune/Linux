#include <iostream>
#include <string>
#include <cstring>
using namespace std;

union StringInspector {
    string str;  // 字符串对象
    char buffer[32];  // 用于查看字符串内部存储的缓冲区
    
    // 构造函数：初始化字符串
    StringInspector(const char* s) {
        new (&str) string(s); // 正确构造字符串
    }
    
    // 析构函数：销毁字符串
    ~StringInspector() {
        str.~basic_string(); // 显式销毁字符串
    }
    
    // 打印字符串信息和内存内容
    void print() const {
        // 打印字符串基本信息
        cout << "字符串: \"" << str << "\"\n"
                  << "长度: " << str.size() 
                  << ", 容量: " << str.capacity() << "\n";
        
        // 打印内存内容
        cout << "内存内容: ";
        for (size_t i = 0; i < sizeof(string); i++) {
            // 将内存内容转换为十六进制输出
            cout << hex << (static_cast<int>(buffer[i]) & 0xFF) << " ";
        }
        cout << "\n\n";
    }
};

int main() {
    // 短字符串 - 应使用 SSO
    {
        cout << "=== 短字符串示例 ===\n";
        StringInspector shortStr("Hello");
        shortStr.print();
    }
    
    // 长字符串 - 应使用堆分配
    {
        cout << "=== 长字符串示例 ===\n";
        StringInspector longStr("这是一个较长的字符串，长度超过SSO限制");
        longStr.print();
    }
    
    return 0;
}
