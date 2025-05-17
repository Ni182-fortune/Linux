#include <my_header.h>

int getDirNum(char *path){
    int num = 0;
    DIR *dirp = opendir(path);
    while(1){
        struct dirent *dt = readdir(dirp);
        if(dt == NULL){
            return num;
        }
        if(dt->d_type == DT_DIR && strcmp(dt->d_name, ".") != 0 && strcmp(dt->d_name, "..") != 0){
            num++;
            char buf[300] = {0};
            sprintf(buf, "%s/%s", path, dt->d_name);
            int son_num = getDirNum(buf);

            num += son_num;
        }
    }
    return 0;
}

int main(void){                                  
    int sum = getDirNum("./test");
    printf("The total of directory: %d\n", sum);
    return 0;
}

