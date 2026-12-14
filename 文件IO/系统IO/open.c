#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    // 打开文件
    int fd;
    // fd=open("1.txt",O_RDWR);

    // if(fd<0)
    // {
    //     //输出错误信息
    //     perror("open ");
    //     return -1;
    // }
    // printf("open fiale ok\n");

    // //关闭文件
    // close(fd);

    // 创建
    fd = open("2.txt", O_RDWR | O_CREAT);

    // 清空
    fd = open("2.txt", O_RDWR | O_TRUNC);

    if (fd < 0)
    {
        // 输出错误信息
        perror("open ");
        return -1;
    }
    printf("open fiale ok\n");

    // 关闭文件
    close(fd);
    return 0;
}