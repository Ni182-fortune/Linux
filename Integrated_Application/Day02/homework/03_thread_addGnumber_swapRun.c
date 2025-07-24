#include <my_header.h>
#include <pthread.h>

pthread_mutex_t mutex;
pthread_cond_t cond;
int flag = 0;

int Gnumber = 0;

void *threadFunc1(void *)
{
    int count = 100000;
    while(count-- > 0)
    {   
        pthread_mutex_lock(&mutex);
        while(flag == 1)
        {
            pthread_cond_wait(&cond, &mutex);
        }
        ++Gnumber;
        printf("111 sub thread Gnumber: %d\n", Gnumber);
        flag = 1;
        // 唤醒线程2
        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&mutex);
    }

}

void *threadFunc2(void *)
{
    int count = 100000;
    while(count-- > 0)
    {
        while(flag == 0)
        {
            pthread_cond_wait(&cond, &mutex);
        }
        ++Gnumber;
        printf("222 sub thread Gnumber: %d\n", Gnumber);
        flag = 0;
        // 唤醒线程1
        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&mutex);
    }

}


int main(int argc, char *argv[]){ 
    // 对锁和条件变量进行初始化
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // 创建两个线程
    pthread_t pthid1, pthid2;
    pthread_create(&pthid1, NULL, threadFunc1, NULL);
    pthread_create(&pthid2, NULL, threadFunc2, NULL);

    // 等待子线程执行结束
    pthread_join(pthid1, NULL);
    pthread_join(pthid2, NULL);

    //打印Gnumber的值
    printf("\nGnumber = %d\n\n", Gnumber);

    return 0;
}

