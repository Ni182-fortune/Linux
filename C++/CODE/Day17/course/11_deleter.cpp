#include <iostream>
#include <memory>
#include <string.h>
using std::cout;
using std::endl;
using std::unique_ptr;
using std::shared_ptr;

void test(){
    FILE *fp = fopen("a.txt", "a+");
    const char *pstr = "hello, world";
    fwrite(pstr, 1, strlen(pstr), fp);
    fclose(fp);
}

// 使用智能指针，错误用法
void test2(){
    unique_ptr<FILE> up(fopen("b.txt", "a+"));
    const char *pstr = "hello,world";
    fwrite(pstr, 1, strlen(pstr), up.get());
    // 先是手动释放了一次，然后程序结束后unique_ptr自动释放一次
    // 产生了double free
    fclose(up.get());
}

// 自定义删除器
class FileDeleter{
public:
    // 函数重载
    void operator()(FILE *fp){
        if(fp){
            fclose(fp);
        }
    }
};

void test3(){
    unique_ptr<FILE, FileDeleter> up(fopen("b.txt", "a+"));
    const char *pstr = "hello, world";
    fwrite(pstr, 1, strlen(pstr), up.get());
}

void test4(){
    FileDeleter fd;
    shared_ptr<FILE> sp(fopen("b.txt", "a+"), fd);
    const char *pstr = "111";
    fwrite(pstr, 1, strlen(pstr), sp.get());
}

int main()
{
    test4();
    return 0;
}

