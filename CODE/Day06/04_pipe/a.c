#include <my_header.h>

int main(void){
    char *path = "1.txt";
    int pipe_fd = open("./1.pipe", O_WRONLY);
    int fd = open(path, O_RDWR);
    
    size_t name_len = strlen(path);
    // 写文件名字大小
    write(pipe_fd, &name_len, sizeof(size_t));
    // 写文件名字
    write(pipe_fd, path, name_len);

    // 写文件长度
    struct stat st;
    stat(path, &st);
    write(pipe_fd, &st.st_size, sizeof(off_t));

    // 写文件内容
    void *p = mmap(NULL, st.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    write(pipe_fd, p, st.st_size);
    close(pipe_fd);
    close(fd);
    return 0;
}
