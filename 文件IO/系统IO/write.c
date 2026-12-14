#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include<string.h>


int main(int argc, char **argv)
{
    // 打开文件
    int fd;
    int len;
    char buf[] = "usgdd";
    
    fd = open("1.txt", O_RDWR);
    //追加内容
    //fd = open("1.txt", O_RDWR|O_APPEND);

    if (fd < 0)
    {
        // 输出错误信息
        perror("open ");
        return -1;
    }
    printf("open fiale ok\n");

    // 写入文件
   len = write(fd, buf, strlen(buf));

   if(len<0)
   {
    printf("write ");
    close(fd);
    return -1;
   }
   printf("write %d bytes:%s\n",len,buf);

    // 关闭文件
    close(fd);
}