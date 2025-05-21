#include <my_header.h>

int main(int argc, char *argv[]){
   ARGS_CHECK(argc, 3);
   int fd1 = open(argv[1], O_RDONLY);
   int fd2 = open(argv[2], O_RDONLY);
   ERROR_CHECK(fd1, -1, "open");
   ERROR_CHECK(fd2, -1, "open");
   char buf1[1024] = {0};
   char buf2[1024] = {0};
   ssize_t ret1 = read(fd1, buf1, sizeof(buf1));
   ssize_t ret2 = read(fd2, buf2, sizeof(buf2));
   if(ret1 != ret2){
       printf("The contents of two files are not consistent!\n");
   } else {
       if(strcmp(buf1, buf2) == 0){
           printf("The contents of two files are consistent!\n");
       } else {
            printf("The contents of two files are not consistent!\n");
       }
   }
    
    close(fd1);
    close(fd2);
    return 0;
}

