#include <my_header.h>


int main(){
    int fd1 = open("./test/1.txt", O_RDONLY);
    int fd2 = open("./zs/1.txt", O_RDWR|O_CREAT, 0666);
    ERROR_CHECK(fd1, -1, "open");
    ERROR_CHECK(fd2, -1, "open");
    while(1){
        char buf[1024] = {0};
        ssize_t num = read(fd1, buf, sizeof(buf));
        if(num == 0){
            break;
        }
        write(fd2, buf, num);
    }
    close(fd1);
    close(fd2);
    return 0;
}

