#include <stdio.h>     //printf函数
#include <unistd.h>    //exec函数
#include <stdlib.h>    //exit函数
#include <sys/types.h> //wait函数 fork函数
#include <sys/wait.h>

int main(int argc, char const *argv[])
{
    // 创建子进程
    pid_t pid = fork();

    // 父进程
    if (pid > 0)
    {
        // 等待子进程退出
        int status;
        int ret = waitpid(pid, &status, 0);
        if (ret)
        {
            if (WIFEXITED(status))
            {
                printf("[%d]:的子进程%d正常退出,其退出值为：%d\n", getpid(), ret, WEXITSTATUS(status));
            }
            else
            {
                printf("暂时没有僵尸进程\n");
            }
        }
    }
    // 子进程
    else if (pid == 0)
    {
        printf("加载新程序之前的的代码\n");

        //execl函数
        execl("./qq", "./qq", "3", NULL);

        //execlp函数
        execlp("./qq", "./qq", "3", NULL);

        //execle函数
        char *envp[] = {"MY_ENV_VAR=my_value", NULL};
        execle("./qq", "./qq", "3", NULL, envp);

        char *args[] = {"./qq", "3", NULL};
        //execv函数
        execv("./qq", args);

        //execvp函数
        execvp("./qq", args);
        
        //execve函数
        char *envp[] = {NULL};
        execve("./qq", args, envp);
    }
    return 0;
}