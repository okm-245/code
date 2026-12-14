#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

// 线程函数
void* routine(void *arg __attribute__((unused)))    // 这个线程函数参数不使用的话，可以在此处添加
{
    int count = 0;
    while (1)
    {
        printf("我还活着...........\n");
        sleep(1);
        count++;
        if(count == 5)
            break;
    }

    // 线程退出
    pthread_exit(NULL);
    
}


// 主函数
int main(int argc, char const *argv[])
{   
    // 1、初始化属性变量，并将分离属性添加进去
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);    // 利用具体的函数将属性设置为自己想要的状态


    // 2、以分离属性启动线程
    pthread_t tid;
    pthread_create(&tid, &attr, routine, NULL);


    // 3、分离的线程无法接合
    int errno = pthread_join(tid, NULL);                            // 线程启动前分离，本来这个地方是阻塞状态的，因为线程拥有分离特性，此处的接合没用了，也不阻塞
    if(errno != 0)
    if(errno != 0)
    {
        perror("接合线程失败\n");  
    }

    // 4、退出主线程
    pthread_exit(NULL);
    printf("111111111111111111\n");

}

