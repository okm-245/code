#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char **argv)
{
    // 打开文件
    int fd;
    int len;
    char buf[50] ={0};

    fd = open("goods.txt", O_RDWR);
    // 追加内容
    // fd = open("1.txt", O_RDWR|O_APPEND);

    if (fd < 0)
    {
        // 输出错误信息
        perror("open ");
        return -1;
    }
    printf("open fiale ok\n");

    while (1)
    {
        // 读文件
        len = read(fd, buf, strlen(buf));

        if (len < 0)
        {
            printf("write ");
            close(fd);
            break;
        }
        if (len == 0)
        {
            printf("over\n");
            break;
        }
    }

    printf("read %d bytes:%s\n", len, buf);

    // 写入文件

    write(fd, "jif", 3);

    len = read(fd, buf, strlen(buf));
    lseek(fd,0,SEEK_SET);
    printf("read %d bytes:%s\n", len, buf);

    // 关闭文件
    close(fd);
    return 0;
}