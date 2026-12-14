#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>

int main(void)
{
    // 创建匿名管道
    int fd[2];
    pipe(fd);

    // 子进程
    if(fork() == 0)
    {
        // 向父进程打招呼
        char *msg = "hello parent!";
        write(fd[1], msg, strlen(msg));

        exit(0);
    }

    // 父进程
    else
    {
        char buf[50];
        bzero(buf, 50);

        // 静静地等待子进程的消息 
        read(fd[0], buf, 50);

        printf("来自子进程: %s\n", buf);
        exit(0);
    }
}
