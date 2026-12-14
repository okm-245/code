#include <stdio.h>      
#include <sys/types.h>  
#include <unistd.h>     
#include <stdlib.h>     
#include <sys/wait.h>
#include <errno.h>        
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define FIFO1_FILE "/home/okm/fifo1"   // 读
#define FIFO2_FILE "/home/okm/fifo2"   // 写，gec是你的用户名，不要写错了

// 主函数
int main(int argc, char const *argv[])
{
    // 1、创建子进程(父进程本来就存在，不需要你创建)

    pid_t pid = fork();     // 父进程
    if (pid > 0)
    {
        // 1、判断文件是否存在, 如果存在则不用创建了
        if(access(FIFO1_FILE, F_OK) == -1)  // 返回0，代表文件存在， 返回-1，代表文件不存在(或者其它错误)
        {
            // 创建具名(有名)具名管道文件1
            if (mkfifo(FIFO1_FILE, 0777) == -1)
            {
                printf("PROBLEM: mkfifo fifo1 error; REASON: %s; LINE: %d;\n", strerror(errno), __LINE__);
                return -1;  
            } 
        }
        // 2、打开具名具名管道文件1
        int fifo1_fd = open(FIFO1_FILE, O_RDWR);
        if(fifo1_fd == -1)
        {
            printf("PROBLEM: open fifo1 error; REASON: %s; LINE: %d;\n", strerror(errno), __LINE__);
            return -2;  
        }

         // 3、从具名管道文件1中读取数据
        while(1)
        {
            char recv_buf[1024] = {0}; 
            read(fifo1_fd, recv_buf, sizeof(recv_buf));
            printf("从fifo1具名管道文件接收到的数据为: %s\n", recv_buf);

            if(strcmp(recv_buf, "exit") == 0)
                break;

        }

        // 4、关闭具名管道文件1
        close(fifo1_fd);
    }
    else if(pid == 0)            // 子进程
    {
        // 1、判断文件是否存在, 如果存在则不用创建了
        if(access(FIFO2_FILE, F_OK) == -1)  // 返回0，代表文件存在， 返回-1，代表文件不存在(或者其它错误)
        {
            // 创建具名(有名)具名管道文件2
            if (mkfifo(FIFO2_FILE, 0777) == -1)
            {
                printf("PROBLEM: mkfifo fifo2 error; REASON: %s; LINE: %d;\n", strerror(errno), __LINE__);
                return -3;  
            } 

        }

        // 2、打开具名具名管道文件2
        int fifo2_fd = open(FIFO2_FILE, O_RDWR);
        if(fifo2_fd == -1)
        {
            printf("PROBLEM: open fifo2 error; REASON: %s; LINE: %d;\n", strerror(errno), __LINE__);
            return -4;  
        }



         // 3、写入数据到具名管道文件2中
        while(1)
        {
            // a、准备要发送的数据
            printf("请输入要发送的数据:\n");
            char send_buf[1024] = {0};
            scanf("%s", send_buf);
            while(getchar() != '\n');

            // b、把数据发送出去
            write(fifo2_fd, send_buf, strlen(send_buf));
            if(strcmp(send_buf, "exit") == 0)
                    break;

        }

        // 4、关闭具名管道文件2
        close(fifo2_fd);
    }

    
    return 0;
}
