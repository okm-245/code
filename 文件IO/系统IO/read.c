#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    // 打开文件
    int fd;
    int len;
    char buf[50] = {0};
    

    fd = open("1.txt", O_RDWR);

    if (fd < 0)
    {
        // 输出错误信息
        perror("错误 ");
        return -1;
    }
    printf("文件打开成功\n");

    // 读取文件
    len = read(fd, buf, sizeof(buf));

    if (len < 0)
    {
        printf("错误 ");
        close(fd);
        return -1;
    }

    printf("读取 %d 内容:%s\n", len, buf);

    关闭文件
    close(fd);
}