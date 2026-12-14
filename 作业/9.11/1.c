#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

#define N 5
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

int array[N][N] = {
    {10, 20, 30, 40, 50},
    {11, 22, 33, 44, 55},
    {66, 77, 88, 99, 11},
    {12, 31, 12, 34, 45},
    {12, 43, 45, 66, 77}};

int total_sum = 0;

void *add1(void *arg)
{
    
    pthread_mutex_lock(&m);
    int sum = 0;
    for (int j = 0; j < N; j++)
    {
        sum += array[0][j];
    }
    total_sum += sum;
    printf("线程 1 sum: %d\n", sum);
    pthread_mutex_unlock(&m);
    return NULL;
}
void *add2(void *arg)
{
    
    pthread_mutex_lock(&m);
    int sum = 0;
    for (int j = 0; j < N; j++)
    {
        sum += array[1][j];
    }
    total_sum += sum;
    printf("线程 2 sum: %d\n", sum);
    pthread_mutex_unlock(&m);
    return NULL;
}
void *add3(void *arg)
{
    
    pthread_mutex_lock(&m);
    int sum = 0;
    for (int j = 0; j < N; j++)
    {
        sum += array[2][j];
    }
    total_sum += sum;
    printf("线程 3 sum: %d\n", sum);
    pthread_mutex_unlock(&m);
    return NULL;
}
void *add4(void *arg)
{
    
    pthread_mutex_lock(&m);
    int sum = 0;
    for (int j = 0; j < N; j++)
    {
        sum += array[3][j];
    }
    total_sum += sum;
    printf("线程 4 sum: %d\n", sum);
    pthread_mutex_unlock(&m);
    return NULL;
}
void *add5(void *arg)
{
    
    pthread_mutex_lock(&m);
    int sum = 0;
    for (int j = 0; j < N; j++)
    {
        sum += array[4][j];
    }
    total_sum += sum;
    printf("线程 5 sum: %d\n", sum);
    pthread_mutex_unlock(&m);
    return NULL;
}
int main()
{
    // 1、初始化互斥锁
    pthread_mutex_init(&m, NULL);

    // 2、创建并启动子线程
    pthread_t add1_tid;
    pthread_t add2_tid;
    pthread_t add3_tid;
    pthread_t add4_tid;
    pthread_t add5_tid;

    pthread_create(&add1_tid, NULL, add1, NULL);
    pthread_create(&add2_tid, NULL, add2, NULL);
    pthread_create(&add3_tid, NULL, add3, NULL);
    pthread_create(&add4_tid, NULL, add4, NULL);
    pthread_create(&add5_tid, NULL, add5, NULL);

    // 3、等待子线程完成
   
        pthread_join(add1_tid, NULL);
        pthread_join(add2_tid, NULL);
        pthread_join(add3_tid, NULL);
        pthread_join(add4_tid, NULL);
        pthread_join(add5_tid, NULL);
    

    // 4、销毁互斥锁
    pthread_mutex_destroy(&m);

    printf("总和: %d\n", total_sum);

    return 0;
}