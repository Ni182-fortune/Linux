#include <my_header.h>

typedef struct {
    int st_num; //学号 
    char name[20];
    float grade;
}student;

int main(void){                                  
    student s[3] = {
        {1, "zs", 99},
        {2, "ls", 88},
        {3, "ww", 77}
    };
    int fd = open("./1.txt", O_RDWR);
    write(fd, s, sizeof(student) * 3);
    lseek(fd, 0, SEEK_SET);
    printf("----------------------------------\n");
    for(int i = 0; i < 3; i++){
        printf("st_num: %d  name: %s  grade: %.2f\n", s[i].st_num, s[i].name, s[i].grade);
    }
    printf("----------------------------------\n");
    close(fd);

    return 0;
}
