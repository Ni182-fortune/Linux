#include <my_header.h>

int main(int argc, char *argv[]){                                  
    // 保存一份STDOUT_FILENO的副本
    int saved_stdout = dup(STDOUT_FILENO);
    int pipe_fd = open("1.pipe", O_WRONLY);
    ERROR_CHECK(pipe_fd, -1, "open");
    printf("Helloworld\n");
    dup2(pipe_fd, STDOUT_FILENO);
    printf("Helloworld\n");
    dup2(saved_stdout, STDOUT_FILENO);
    printf("Helloworld\n");
    close(pipe_fd);
    close(STDOUT_FILENO);
    close(saved_stdout);
    return 0;
}

