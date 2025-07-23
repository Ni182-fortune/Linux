#include <my_header.h>
#include <pthread.h>
#include <unistd.h>


void *start_rountine(void *arg)
{
    int num = *(int *)arg;
    printf("**start_routine %d\n", num);
    sleep(2); // 模拟工作状态
    // 分配内存用于返回值
    int *result = (int *)malloc(sizeof(int));
    *result = num * 100;
    pthread_exit(result);
}

#if 0
void *start_rountine2(void *arg)
{
    int num = *(int *)arg;
    printf("222start_routine %d\n", num);
    sleep(2); // 模拟工作状态
    // 分配内存用于返回值
    int *result = (int *)malloc(sizeof(int));
    *result = num * 100;
    pthread_exit(result);
    
}


void *start_rountine3(void *arg)
{
    int num = *(int *)arg;
    printf("333start_routine %d\n", num);
    sleep(2); // 模拟工作状态
    // 分配内存用于返回值
    int *result = (int *)malloc(sizeof(int));
    *result = num * 100;
    pthread_exit(result);

}
#endif

/* Usage:  */
int main(int argc, char *argv[]){                                  
    pthread_t threads[3];
    int thread_args[3];
    void *thread_results[3];
    for(int  i = 0; i < 3; ++i)
    {
        thread_args[i] = i + 1;
        int ret = pthread_create(&threads[i], NULL, start_rountine, &thread_args[i]);
        
        // 对ret的值进行判断
        if(ret != 0)
        {
            fprintf(stderr, "创建编号%d线程失败", i + 1);
            exit(1);
        }
    }
    
    // 等待所有子线程运行结束
    for(int i = 0; i < 3; ++i)
    {
        pthread_join(threads[i], &thread_results[i]);
        printf("编号：%d的线程已结束, 返回值 %d\n", i + 1, *(int *)thread_results[i]);
        // 释放之前申请的堆空间
        free(thread_results[i]);

    }
    printf("所有子线程已结束, 主线程退出\n");
    return 0;
}

