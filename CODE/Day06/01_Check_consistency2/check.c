#include <my_header.h>

/* Usage:  */
int main(int argc, char *argv[]){                                  
    int fd1 = open("a.txt", O_RDWR);
    int fd2 = open("b.txt", O_RDWR);

    struct stat st1, st2;
    fstat(fd1, &st1);
    fstat(fd2, &st2);
    if(st1.st_size != st2.st_size){
        printf("不相等1\n");
        return 0;
    }
    char *p1 = (char*)mmap(NULL, st1.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd1, 0);
    char *p2 = (char*)mmap(NULL, st2.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd2, 0);
    if(strncmp(p1, p2, st1.st_size) != 0){
        printf("不相等2\n");
        return 0;
    }
    printf("相等\n");
    return 0;
}


