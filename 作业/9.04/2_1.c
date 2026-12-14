#include <stdio.h>     //printf函数
#include <unistd.h>    //exec函数
#include <stdlib.h>    //exit函数
#include <sys/types.h> //wait函数 fork函数
#include <sys/wait.h>

int main() 
{
    pid_t pid;
    for (int i = 0; i < 5; i++) { // 可以调整循环次数来控制进程链的长度
        pid = fork();
        if (pid > 0) {
            // 父进程
            printf("父进程 PID: %d\n", getpid());
            exit(0);
        }
    }
    // 最后一个子进程
    printf("最后一个子进程 PID: %d\n", getpid());
    return 0;
}