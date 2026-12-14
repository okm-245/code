#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <inttypes.h> // 添加这一行以包含 inttypes.h

int main(int argc, char **argv)
{
    // 法一：stat
    //  struct stat buf; // 用于存储文件信息的结构体

    // // 使用 stat() 获取文件 "1.txt" 的信息
    // if (stat("1.txt", &buf) == -1)
    // { // 如果获取失败，打印错误信息
    //     perror("获取文件信息失败");
    //     return 1;
    // }

    // 法二：fstat
    int fd;         // 文件描述符
    struct stat buf; // 用于存储文件信息的结构体

    // 打开文件 "example.txt" 以读取模式
    fd = open("1.txt", O_RDONLY);
    if (fd == -1)
    {
        perror("打开文件失败"); // 如果打开失败，打印错误信息
        return 1;
    }

    // 使用 fstat() 获取文件描述符关联的文件信息
    if (fstat(fd, &buf) == -1)
    { // 如果获取失败，打印错误信息
        perror("获取文件信息失败");
        close(fd); // 关闭文件描述符
        return 1;
    }

    // 输出文件的一些基本信息
    printf("文件名: 1.txt\n");
    printf("文件类型: %s\n", S_ISREG(buf.st_mode) ? "普通文件" : "非普通文件");
    printf("文件大小: %ld 字节\n", buf.st_size);
    printf("最后访问时间: %ld-%02ld-%02ld %02ld:%02ld:%02ld\n",
           buf.st_atim.tv_sec / 31536000,           // 年份
           (buf.st_atim.tv_sec / 2592000) % 12 + 1, // 月份
           buf.st_atim.tv_sec / 86400 % 32,         // 日
           buf.st_atim.tv_sec / 3600 % 24,          // 小时
           buf.st_atim.tv_sec / 60 % 60,            // 分钟
           buf.st_atim.tv_sec % 60);                // 秒

    return 0;
}
