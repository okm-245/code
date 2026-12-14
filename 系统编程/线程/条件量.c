#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

// 互斥锁变量
pthread_mutex_t m;

// 条件量
pthread_cond_t  c;

// 余额
int balance = 99;

// 线程函数 - 充钱
void* ChargeMoney(void *arg __attribute__((unused)))    // 这个线程函数参数不使用的话，可以在此处添加
{
    // 1、将自身设置为分离属性(此线程函数结束后，自动有人给它收尸)
    pthread_detach(pthread_self());     

    // 2、正常运行的线程功能
    while (1)
    {
        pthread_mutex_lock(&m);             // 加锁
        balance =  balance + 50;           // 充钱
        printf("儿砸，我给你充钱了: balance = %d\n", balance);
        pthread_cond_signal(&c);            // 儿砸，我给你充钱了
        pthread_mutex_unlock(&m);           // 解锁
        sleep(1);
    }

    // 线程退出
    pthread_exit(NULL);

}

// 线程函数 - 消费
void* Consumption(void *arg __attribute__((unused)))    // 这个线程函数参数不使用的话，可以在此处添加
{
    // 1、将自身设置为分离属性(此线程函数结束后，自动有人给它收尸)
    pthread_detach(pthread_self());     

    // 2、正常运行的线程功能
    while (1)
    {
        pthread_mutex_lock(&m);            // 加锁
        if(balance<100)
        {
            printf("爸，妈，爆金币: balance = %d\n", balance);
            pthread_cond_wait(&c, &m);
        }
        // printf("我花了balance = %d这么多钱\n", balance);
        balance =  balance - 100;           // 消费
        pthread_mutex_unlock(&m);           // 解锁
        sleep(1);

    }

    // 线程退出
    pthread_exit(NULL);

}


// 主函数
int main(int argc, char const *argv[])
{
    // 1、初始化互斥锁、条件量
    pthread_mutex_init(&m, NULL);
    pthread_cond_init(&c, NULL);

    // 2、创建并启动子线程
    pthread_t ChargeMoney_tid;
    pthread_t Consumption_tid;

    pthread_create(&ChargeMoney_tid, NULL, ChargeMoney, NULL);
    pthread_create(&Consumption_tid, NULL, Consumption, NULL);

    // 3、主线程
    while (1)
    {
        sleep(1);
    }


    // 4、销毁互斥锁
    pthread_mutex_destroy(&m);
    

}