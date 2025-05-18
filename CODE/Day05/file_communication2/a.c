#include <my_header.h>

int main(void){
    // a写文件
    FILE *fp = fopen("./1.txt", "w"); 
    ERROR_CHECK(fp, NULL, "./1.txt");
    size_t byte_read;
    // 从stdin读取并写入文件
    while((byte_read = fgetc(stdin)) != '\n'){
        fputc(byte_read, fp);
    }
    fclose(fp);
    return 0;
}

