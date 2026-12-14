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
    

    // 3、接收信息
    // a、定义消息类型
    struct message msg;
    int num = 0;

    while (1)
    {
        printf("请输入要接收的类型：\n");
        scanf("%d", &num);
        while (getchar() != '\n');

        switch (num)
        {
            case 1:
                while (1)
                {
                    int ret_m = msgrcv(msgid, &msg, 80, 1, 0);
                    if (ret_m == -1)
                    {
                        printf("消息队列数据类型1全部接收完毕\n");
                        break;
                    }
                    else
                        printf("msg.mtext = %s\n", msg.mtext);
                }
                
                break;
            
            case 2:
                while (1)
                {
                    int ret_m = msgrcv(msgid, &msg, 80, 2, 0);
                    if (ret_m == -1)
                    {
                        printf("消息队列数据类型1全部接收完毕\n");
                        break;
                    }
                    else
                        printf("msg.mtext = %s\n", msg.mtext);
                }
                break;
        }
        
    }
    


    return 0;
}
