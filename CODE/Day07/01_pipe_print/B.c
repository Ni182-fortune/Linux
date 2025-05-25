#include <my_header.h>


int main(int argc, char *argv[]){                                  
    int pipe_fd = open("1.pipe", O_RDONLY);
    ERROR_CHECK(pipe_fd, -1, "open");
    char buf[256] = {0};
    read(pipe_fd, buf, sizeof(buf));
    printf("%s\n", buf);
    close(pipe_fd);
    return 0;
}

