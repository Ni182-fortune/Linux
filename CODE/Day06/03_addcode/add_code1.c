#include <my_header.h>

int main(void){                                  
    int fd1 = open("./1.txt", O_RDWR);
    int fd2 = open("./2.txt", O_RDWR);
    dup2(fd1, STDOUT_FILENO);
    printf("Hello\n");
    dup2(fd2, STDERR_FILENO);
    fprintf(stderr, "World\n");
    close(STDOUT_FILENO);
    close(STDERR_FILENO);
    close(fd1);
    close(fd2);
    return 0;
}

