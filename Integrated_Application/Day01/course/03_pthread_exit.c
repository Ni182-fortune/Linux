#include <my_header.h>

#include <pthread.h>
#include <unistd.h>

void *start_routine(void *arg)
{
    printf("**sub thread is running.\n");
    printf("**sub thread id is %ld\n", pthread_self());

    sleep(5);

    pthread_exit(NULL);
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
    // pthread_join是一个阻塞式函数
    pthread_join(pthid, NULL);

    printf("main thread is exiting\n");

    return 0;

}

