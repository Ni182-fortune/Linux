#include <my_header.h>

#include <pthread.h>
#include <unistd.h> // 使用sleep()
#include <stdlib.h> // 使用malloc()

void *start_routine(void *arg)
{
    printf("**sub thread is running.\n");
    printf("**sub thread id is %ld\n", pthread_self());

    // 在子线程中申请堆空间的资源
    int *pVal = (int *)malloc(sizeof(int));
    *pVal = 10;
    printf("sub thread pVal: %p\n", pVal);
    /* sleep(5); */
    // 先试试不强转,看看会不会有影响
    pthread_exit(pVal);
}

/* Usage:  */
int main(int argc, char *argv[]){                                  
    pthread_t pthid = 0;
    // pthread_create函数的第一个参数传地址，是为了传入传出值
    pthread_create(&pthid, NULL, start_routine, NULL);

    // 打印pthid
    printf("main: sub thread id is %ld\n", pthid);
    printf("main thread id is %ld\n", pthread_self());

    printf("main thread is running \n");
    
    void *ret = NULL;
    // pthread_join是一个阻塞式函数,利用第二个参数void**进行传入传出
    pthread_join(pthid, &ret);

    // 以16进制打印ret的值
    printf("ret: %p\n", ret);
    // 验证里面的值是不是10
    int *p = (int *)ret;
    printf("*p = %d, p = %p\n", *p, p);
    free(p);

    printf("main thread is exiting\n");

    return 0;

}

