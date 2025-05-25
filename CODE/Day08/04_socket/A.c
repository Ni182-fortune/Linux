#include <my_header.h>

int main(void){
    // 1.设置socket函数
    char *port = "8080";
    char *ip = "127.0.0.0";
    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    ERROR_CHECK(sock_fd, -1, "socket");
    struct sockaddr_in sock; // 设置IPv4格式的结构体
    sock.sin_family = AF_INET;
    sock.sin_port = htons(atoi(port));
    sock.sin_addr.s_addr = inet_addr(ip);
    // 2.让操作系统随机分配端口
    // 3.建立连接
    connect(sock_fd, (struct sockaddr *)&sock, sizeof(sock));
    // 4.发送数据
    char *path = "1.txt";
    int fd = open(path, O_RDWR);
    ERROR_CHECK(fd, -1, "open");
    size_t name_len = strlen(path);
    // 写文件名字大小
    send(sock_fd, &name_len, sizeof(size_t), 0);
    // 写文件名字
    send(sock_fd, path, name_len, 0);

    // 写文件长度
    struct stat st;
    stat(path, &st);
    send(sock_fd, &st.st_size, sizeof(off_t), 0);

    // 写文件内容
    void *p = mmap(NULL, st.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    send(sock_fd, p, st.st_size, 0);
    // 关闭文件
    close(sock_fd);
    close(fd);
    return 0;
}
