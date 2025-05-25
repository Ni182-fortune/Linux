#include <my_header.h>

int main(void){
    // 1.设置socket函数
    char *port = "8080";
    char *ip = "0.0.0.0";
    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    ERROR_CHECK(sock_fd, -1, "socket");
    struct sockaddr_in sock;
    sock.sin_family = AF_INET;
    sock.sin_port = htons(atoi(port)); // 字符串转大端表示的int型数据
    sock.sin_addr.s_addr = inet_addr(ip);
    
    // 2.绑定IP和端口
    bind(sock_fd, (struct sockaddr *)&sock, sizeof(sock));
    
    // 3.监听端口
    listen(sock_fd, 10);

    // 4.换新的socket对象,用于跟客户进行通信
    int net_fd = accept(sock_fd, NULL, NULL);

    // 5.读信息
    // 读文件名大小
    size_t name_len = 0;
    recv(net_fd, &name_len, sizeof(size_t), 0);
    // 读文件名
    char name[256] = {0};
    recv(net_fd, name, name_len, 0);
    // 新建文件夹
    mkdir("cp", 0777);
    chdir("cp");
    // 若文件不存在则创建文件保存
    int fd = open(name, O_RDWR | O_CREAT, 0600);
    ERROR_CHECK(fd, -1, "open");
    // 读取文件内容长度
    off_t file_size = 0;
    recv(net_fd, &file_size, sizeof(off_t), 0);
    ftruncate(fd, file_size);
    // 读取文件内容
    void *p = mmap(NULL, file_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    
    // 循环读取文件内容
    int count = 0;
    while(count < file_size){
        int ret = recv(net_fd, (char*)p + count, file_size, 0);
        count += ret;
    }
    // 解除内存映射区域
    munmap(p, file_size);
    // 6.关闭文件
    close(net_fd);
    close(fd);
    close(sock_fd);
    return 0;
}
