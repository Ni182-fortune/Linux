#include <my_header.h>
#include <unistd.h>      // Linux专用头文件（usleep）
#include <sys/file.h>    // 文件锁支持
#define A_WRITE_FILE "./1.txt"   // a写入，b读取
#define B_WRITE_FILE "./2.txt"   // b写入，a读取

void clear_file(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file){
        fclose(file); // 清空文件内容
    }
}

int main(void){
    char input[1024];
    char reply[1024];
    FILE *file;
    
    // 初始化清空文件
    clear_file(A_WRITE_FILE);
    clear_file(B_WRITE_FILE);

    while(1){
        // 1.读取用户输入
        printf("[A] 请输入消息：");
        char *in = fgets(input, sizeof(input), stdin);
        if(in == NULL){
            break;
        }
        
        // 2.写入文件1.txt，加锁避免冲突
        file = fopen(A_WRITE_FILE, "w");
        if(file){
            flock(fileno(file), LOCK_EX); //加锁
            fputs(input, file);
            flock(fileno(file), LOCK_UN); // 解锁
            fclose(file);
        } else {
            perror("[A] 写入失败");
            exit(1);
        }

        // 3.等待b的回复
        while(1){
            file = fopen(B_WRITE_FILE, "r");
            if(file){
                flock(fileno(file), LOCK_EX); // 加锁
                fgets(reply, sizeof(reply), file);
                flock(fileno(file), LOCK_UN); // 解锁
                remove(B_WRITE_FILE); // 删除文件
                printf("[B] 回复：%s", reply);
                break;
            }
            usleep(100000); // 休眠100ms
        }
            
    }
    return 0;
}

