#include <stdio.h>     //printf函数
#include <unistd.h>    //exec函数
#include <stdlib.h>    //exit函数
#include <sys/types.h> //wait函数 fork函数
#include <sys/wait.h>

int main()
{
    pid_t pid;
    for (int i = 0; i < 5; i++)
    { // 可以调整循环次数来控制进程链的长度
        pid = fork();
        if (pid == 0)
        {
            // 子进程
            printf("子进程 PID: %d\n", getpid());
            if (i < 4)
            {
                // 不是最后一个子进程继续派生
                pid = fork();
                if (pid > 0)
                {
                    exit(0);
                }
            }
        }
        else
        {
            // 父进程等待子进程结束
            wait(NULL);
            break;
        }
    }
    if (pid > 0)
    {
        // 父进程
        printf("父进程 PID: %d\n", getpid());
    }
    return 0;
}