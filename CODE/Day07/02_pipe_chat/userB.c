#include <my_header.h>

int main(int argc, char *argv[]){
    int fd_r = open("1.pipe", O_RDONLY);
    int fd_w = open("2.pipe", O_WRONLY);
    struct timeval tv = {10, 0};
    while(1){
        // 1.设置监听集合以及接收消息的数组
        fd_set set;
        char buf[1024] = {0};

        // 2.初始化监听集合并设置监听对象
        FD_ZERO(&set);
        FD_SET(fd_r, &set);
        FD_SET(STDIN_FILENO, &set);
        
        // 3.调用select函数监听
        int ret_sel = select(fd_r + 1, &set, NULL, NULL, &tv);
        if(ret_sel == 0){
            printf("连接超时\n");
            break; // 超时
        }
        // 4.监听到A发来的消息
        if(FD_ISSET(fd_r, &set)){
            bzero(buf, sizeof(buf));
            int ret = read(fd_r, buf, sizeof(buf));
            if(ret == 0){
                printf("对方断开了连接\n");
                break;
            }
            printf("[A]: %s\n", buf);
            tv.tv_sec = 10;
            tv.tv_usec = 0;
        }
        if(FD_ISSET(STDIN_FILENO, &set)){
            bzero(buf, sizeof(buf));
            int read_ret = read(STDIN_FILENO, buf, sizeof(buf));
            if(read_ret == 0){
                break;
            }
            write(fd_w, buf, sizeof(buf));
        }
    }
    close(fd_r);
    close(fd_w);
    return 0;
}

