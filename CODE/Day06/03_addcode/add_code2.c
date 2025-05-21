#include <my_header.h>

int main(void){                                  
    int fd1 = open("./1.txt", O_RDWR | O_APPEND);
    dup2(fd1, STDOUT_FILENO);
    printf("Hello\n");
    dup2(fd1, STDERR_FILENO);
    fprintf(stderr, "World\n");
    close(STDOUT_FILENO);
    close(STDERR_FILENO);
    close(fd1);
    return 0;
}

