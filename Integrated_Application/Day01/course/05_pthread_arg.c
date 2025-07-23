#include <my_header.h>

#include <pthread.h>
#include <unistd.h> // 使用sleep()
#include <stdlib.h> // 使用malloc()

//全局变量位于全局静态区
int gNumber = 1;// 全局变量被主线程和子线程共享

void *start_routine(void *arg)
{
    printf("**sub thread is running.\n");
    printf("**sub thread id is %ld\n", pthread_self());

    // 在子线程中申请堆空间的资源
    int *pVal = (int *)malloc(sizeof(int));
    *pVal = 10;
    printf("**sub thread pVal: %p\n", pVal);
    printf("**sub thread gNumber: %d, %p\n", gNumber, &gNumber);
    /* sleep(5); */
    
    int *pt = (int *)arg;
    printf("**sub thread *pt: %d, pt: %p", *pt, pt);
    *pt = 666;

    pthread_exit(pVal);
}

/* Usage:  */
int main(int argc, char *argv[]){                                  
    printf("main thread gNumber: %d, %p\n", gNumber, &gNumber);
    //在main函数栈空间中定义的整型变量
    int number = 10;//是一个局部变量
    printf("1 main thread number: %d, %p\n", number, &number);

    pthread_t pthid = 0;
    // pthread_create函数的第一个参数传地址，是为了传入传出值
    pthread_create(&pthid, NULL, start_routine, &number);
    
    
    void *ret = NULL;
    // pthread_join是一个阻塞式函数,利用第二个参数void**进行传入传出
    pthread_join(pthid, &ret);
    
    // 再次读取number的值666
    printf("\n2 main thread number: %d, %p\n", number, &number);

    // 以16进制打印ret的值
    printf("ret: %p\n", ret);
    // 验证里面的值是不是10
    int *p = (int *)ret;
    printf("*p = %d, p = %p\n", *p, p);
    free(p);

    printf("main thread is exiting\n");

    return 0;

}

