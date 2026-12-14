#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>


int main(void)
{

    // // 1、获取进程和进程组号
    pid_t pid = fork();
    printf("父进程ID = %d\n", getpid());   // 获取父进程号
    printf("子进程ID = %d\n", pid);        // 获取子进程号
    pid_t pgid = getpgid(pid);            // 获取进程组号
    printf("pgid = %d\n", pgid);


    // 2、设置进程和进程组
    // 将指定的进程加入到进程组组
    setpgid(pid ,getpgid(pid));    

    // 3、对进程组进行控制并发送信号
    char buf[128] = {0};
    sprintf(buf, "kill -9 %d", getpgid(0));
    system(buf);

    while(1);

}