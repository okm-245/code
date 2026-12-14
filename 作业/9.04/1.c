#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() 
{
    int numChildren = 5; // 可以根据需要调整子进程的数量
    for (int i = 0; i < numChildren; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            // 子进程
            printf("Child process with PID: %d\n", getpid());
            exit(0);
        }
    }
    // 父进程等待所有子进程结束
    for (int i = 0; i < numChildren; i++) {
        wait(NULL);
    }
    // 父进程最后打印自己的 PID
    printf("Parent process with PID: %d\n", getpid());
    return 0;
}