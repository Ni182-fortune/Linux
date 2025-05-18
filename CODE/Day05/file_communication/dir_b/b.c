#include <my_header.h>

int main(){
    char *src = "../dir_a/1.txt";
    char *dest = "./2.txt";
    FILE *file = fopen(src, "r");
    FILE *file2 = fopen(dest, "w");
    ERROR_CHECK(file, NULL, src);
    int ch;
    while((ch = fgetc(file)) != EOF){
        fputc(ch, file2);
    }
    fclose(file);
    return 0;
}

