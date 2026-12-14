#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/msg.h>
#include <string.h>

#define KEY_PATH "/home/okm/."

// 消息队列的结构体
struct message
{
    long mtype;     // 1,2,3.。。。。
    char mtext[80];
};

// 线程的ID设置
pthread_t recv_msg_ptid;
pthread_t send_msg_ptid;

// 接收来自程序A的信息
void* recv_msg(void* arg)
{
    // 1、创建消息队列key和ID
    // a、以/home/gec/目录和序号1为系数，产生一个对应的键值
    key_t key = ftok(KEY_PATH, 1);
    if (key == -1)
    {
        perror("ftok error!\n");
    }
    
    // b、创建或打开MSG对象
    int msgid = msgget(key, IPC_CREAT|0666);
    if (msgid == -1)
    {
        perror("msgid error!\n");
    }

    // 2、接收信息
    struct message msg;
    int num = 0;

    while (1)
    {
        // a、接收信息
        bzero(&msg, sizeof(msg));
        int ret_m = msgrcv(msgid, &msg, 80, 1, 0);
        if (ret_m < 0)
        {
            printf("消息队列数据类型1全部接收完毕\n");
            break;
        }
        else
            printf("msg.mtext = %s\n", msg.mtext);

        // b、判断退出条件
        if(strncmp(msg.mtext, "exit", 4) == 0)
            break;
    }

    // 3、删除消息队列对象
    msgctl(msgid, IPC_RMID, NULL);

    // 线程的退出
    pthread_exit(NULL);

    // 线程的接合
    pthread_join(recv_msg_ptid, NULL);  
}

// 发送信息给程序A
void* send_msg(void* arg)
{
    // 1、创建消息队列key和ID
    // a、以/home/gec/目录和序号2为系数，产生一个对应的键值
    key_t key = ftok(KEY_PATH, 2);
    if (key == -1)
    {
        perror("ftok error!\n");
    }
    
    // b、创建或打开MSG对象
    int msgid = msgget(key, IPC_CREAT|0666);
    if (msgid == -1)
    {
        perror("msgid error!\n");
    }

    // 2、发送信息
    struct message msg;
    int num = 0;

    while (1)
    {
        // a、确认消息的类型和数据
        bzero(&msg, sizeof(msg));
        msg.mtype = 1;                   // 消息的类型
        fgets(msg.mtext, 80, stdin);     // 消息内容从键盘(标准输入)获取数据，放到结构体的变量的消息内容里面去

        // b、通过msgsnd函数发送出去，将数据发送给消息队列id
        msgsnd(msgid, &msg, strlen(msg.mtext), 0);

        // c、判断退出条件
        if(strncmp(msg.mtext, "exit", 4) == 0)
            break;
    }

    // 3、删除消息队列对象
    msgctl(msgid, IPC_RMID, NULL);

    // 线程的退出
    pthread_exit(NULL);

    // 线程的接合
    pthread_join(send_msg_ptid, NULL);  
}

// 主函数：发送信息给程序B
int main(int argc, char const *argv[])
{   

    // 1、线程的创建(子线程)
    pthread_create(&recv_msg_ptid, NULL, recv_msg, NULL);   // 接收来自程序A的信息
    pthread_create(&send_msg_ptid, NULL, send_msg, NULL);   // 发送信息给程序A

    // 2、主线程                                             // 什么事都不干，轮询中                                   
    while (1)
    {
        sleep(1);
    }
    

    return 0;
}
