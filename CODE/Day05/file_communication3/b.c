#include <my_header.h>
#include <unistd.h>   // Linux专用头文件
#include <sys/file.h> // 文件锁

#define A_WRITE_FILE "./1.txt"
#define B_WRITE_FILE "./2.txt"

void clear_file(const char *filename){
    FILE *file = fopen(filename, "w");
    if(file){
        fclose(file);
    }
}

int main(void){
    char message[1024];
    char reply[1024];
    FILE *file;
    
    while(1){
        // 1. 等待a的消息
        while(1){
            file = fopen(A_WRITE_FILE, "r");
            if(file){
                flock(fileno(file), LOCK_EX); // 上锁
                fgets(message, sizeof(message), file);
                flock(fileno(file), LOCK_UN); // 解锁
                fclose(file);
                remove(A_WRITE_FILE); // 删除文件
                printf("[A] 消息：%s", message);
                break;
            }
            usleep(100000); // 休眠100ms
        }
        
        // 2.读取用户回复
        printf("[B] 请输入回复：");
        char *out = fgets(reply, sizeof(reply), stdin);
        if(out == NULL){
            break;
        }

        // 3. 写入文件2.txt
        file = fopen(B_WRITE_FILE, "w");
        if(file){
            flock(fileno(file), LOCK_EX);
            fputs(reply, file);
            flock(fileno(file), LOCK_UN);
            fclose(file);
        } else {
            perror("[B] 写入失败");
            exit(1);
        }
    }

    return 0;
}
