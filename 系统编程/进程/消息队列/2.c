#include <stdio.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

#define KEY_PATH "/home/okm/."

struct message
{
    long mtype;     // 1,2,3.。。。。
    char mtext[80];
};

int main(int argc, char const *argv[])
{
    // 1、以/home/gec/目录和序号1为系数，产生一个对应的键值
    key_t key = ftok(KEY_PATH, 1);
    if (key == -1)
    {
        perror("ftok error!\n");
        return -1;
    }
    
    // 2、创建或打开MSG对象
    int msgid = msgget(key, IPC_CREAT|0666);
    if (msgid == -1)
    {
        perror("msgid error!\n");
        return -2;
    }
    
    // 3、发送数据
    // a、定义消息类型
    struct message msg;

    // b、发送消息
    while (1)
    {
        // 1、消息的类型
        msg.mtype = 2;                   // 消息类型为1

        // 2、消息内容
        fgets(msg.mtext, 80, stdin);     // 从键盘(标准输入)获取数据，放到结构体的变量的消息内容里面去

        // 3、通过消息队列，将数据发送给消息队列id
        msgsnd(msgid, &msg, strlen(msg.mtext), 0);
    }
    



    
    return 0;
}
