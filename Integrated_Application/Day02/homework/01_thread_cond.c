#include <my_header.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t mutex; // 互斥锁
pthread_cond_t cond; // 条件变量

void* threadFunc1(void *)
{
    // 上锁
    pthread_mutex_lock(&mutex);
    printf("\nA->");
    pthread_cond_wait(&cond, &mutex);
    printf("C\n\n");
    // 解锁
    pthread_mutex_unlock(&mutex);
}

void* threadFunc2(void *)
{
    /* sleep(1); */
    pthread_mutex_lock(&mutex);
    printf("B->");
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
}


int main(int argc, char *argv[]){ 
    // 锁和条件变量的初始化
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);
    // 创建线程
    pthread_t pthid1, pthid2;
    pthread_create(&pthid1, NULL, threadFunc1, NULL);
    pthread_create(&pthid2, NULL, threadFunc2, NULL);
    
    // 等待子线程结束
    pthread_join(pthid1, NULL);
    pthread_join(pthid2, NULL);
    
    return 0;
}

