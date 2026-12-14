#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

// 线程函数
void* routine(void *arg __attribute__((unused)))    // 这个线程函数参数不使用的话，可以在此处添加
{
    // 1、将自身设置为分离属性(此线程函数结束后，自动有人给它收尸)
    pthread_detach(pthread_self());     
   
    // 2、正常运行的线程功能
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
    // 1、正常启动线程
    pthread_t tid;
    pthread_create(&tid, NULL, routine, NULL);


    // 2、分离的线程无法接合
    int errno = pthread_join(tid, NULL);                            // 线程启动后分离，这里的结合函数还具有堵塞特性，此处的接合没用了
    if(errno != 0)
    {
        perror("接合线程失败\n");  
    }
    printf("11111111111\n");

    // 3、退出主线程
    pthread_exit(NULL);
    printf("2222222222\n");

}

