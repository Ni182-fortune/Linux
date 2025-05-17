#include <my_header.h>

int getFileSize(char *path){
    DIR *dirp = opendir(path);
    int size = 0;
    while(1){
        struct dirent *dt = readdir(dirp);
        if(dt == NULL){
            return size;
        }
        if(dt->d_type == DT_REG && strcmp(dt->d_name, "1.txt") == 0){
            char buf[300] = {0};
            sprintf(buf, "%s/%s", path, dt->d_name);
            struct stat st;
            stat(buf, &st);
            size += st.st_size;
        } else if(dt->d_type == DT_DIR && strcmp(dt->d_name, ".") != 0 && strcmp(dt->d_name, "..") != 0){
            char buf[300] = {0};
            sprintf(buf, "%s/%s", path, dt->d_name);
            int sonSize = getFileSize(buf);
            size += sonSize;
        }
    }
    return 0;
}

int main(){
    int total = getFileSize("./test");
    printf("The total size of \"1.txt\" is %d bytes.\n", total);
    return 0;
}

