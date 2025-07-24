#include <my_header.h>
#include <pthread.h>

int Gnumber = 0;

void *threadFunc1(void *)
{
    int count = 10000000;
    while(count-- > 0)
    {
        ++Gnumber;
    }

}

void *threadFunc2(void *)
{
    int count = 10000000;
    while(count-- > 0)
    {
        ++Gnumber;
    }

}


int main(int argc, char *argv[]){                                  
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

