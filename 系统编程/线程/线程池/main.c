#include "thread_pool.h"

// 线程函数
void *my_task(void *arg)
{
    int *num = (int*)arg; 
    while (1)
    {
        printf("[%lu][%s] ==> 打印的数据为：%d\n", pthread_self(),__FUNCTION__, *num);
        sleep(1);
    }
    
   
   return NULL;
}


// 主函数
int main(int argc, char const *argv[])
{
    // 1、初始化线程池
    thread_pool_p pool = malloc(sizeof(thread_pool));
    THREAD_POOL_Init(pool, 1);

    // 2、增删查改线程、添加任务(主线程)
    int select  = 0;
    int num[20] = {0};
    int i       = 0;
    while (1)
    {
        printf("请输入要对线程池操作的功能：\n");
        printf("1、添加任务\n");
        printf("2、获取当前线程池的线程的数量\n");
        printf("3、添加线程到线程池中\n");
        printf("4、删除在线程池中的线程\n");
        printf("5、销毁整个线程池\n");
        
        scanf("%d", &select);
        while(getchar()!= '\n');

        switch (select)
        {
            case 1:
                num[i] = rand()%20;
                THREAD_POOL_AddTask(pool, my_task, (void*)&num[i]);
                i++;
                break;

            case 2:
                printf("current thread number is:  %d\n", THREAD_POOL_RemoveThread(pool, 0));
                break;

            case 3:
                THREAD_POOL_AddThread(pool, 1);
                break;

            case 4:
                THREAD_POOL_RemoveThread(pool, 1);
                break;

            case 5:
                THREAD_POOL_Destroy(pool);
                break;
        }
    }


    return 0;
}

