#include <my_header.h>

int main(void){
    int pipe_fd = open("./1.pipe", O_RDONLY);
    // 读文件名大小
    size_t name_len = 0;
    read(pipe_fd, &name_len, sizeof(size_t));
    // 读文件名
    char name[256] = {0};
    read(pipe_fd, name, name_len);
    // 新建文件夹
    mkdir("cp", 0777);
    chdir("cp");
    // 若文件不存在则创建文件保存
    int fd = open(name, O_RDWR | O_CREAT, 0600);
    ERROR_CHECK(fd, -1, "open");
    // 读取文件内容长度
    off_t file_size = 0;
    read(pipe_fd, &file_size, sizeof(off_t));
    ftruncate(fd, file_size);
    // 读取文件内容
    void *p = mmap(NULL, file_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    
    // 循环读取文件内容
    int count = 0;
    while(count < file_size){
        int ret = read(pipe_fd, (char*)p + count, file_size);
        count += ret;
    }
    // 解除内存映射区域
    munmap(p, file_size);
    close(pipe_fd);
    close(fd);
    
    return 0;
}
