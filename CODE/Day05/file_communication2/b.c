#include <my_header.h>

int main(void){
    FILE *fp = fopen("./1.txt", "r"); 
    char buf[1024] = {0};
    char ch; // 接收单个字符
    int i = 0;
    while((ch = fgetc(fp)) != EOF){
        buf[i++] = ch;
    }
    printf("buf: %s\n", buf);
    fclose(fp);
    return 0;
}

