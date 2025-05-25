#include <my_header.h>

int main(int argc, char *argv[]){                                  
    int num = 0x12345678;
    unsigned char *p = (unsigned char*)&num;
    if(*p == 0x12){
        printf("为大端\n");
    }else{
        printf("为小端\n");
    }
    for(int i = 0; i < sizeof(int); i++){
        printf("%2x ", *(p + i));
    }
    printf("\n");
    return 0;
}

