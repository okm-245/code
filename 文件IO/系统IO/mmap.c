#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>

int main(int argc, char **argv)
{
    //打开test.txt，访问方式为可读可写，成功返回文件描述符（file descriptor）
    // O_CREAT:欲打开的文件不存在则自动建立该文件
    int fd = open("1.txt", O_RDWR);

    if (fd < 0)
    {
        perror("open");

        return -1;
    }

    int len = lseek(fd,0,SEEK_END);

    printf("sysconf (_SC_PAGESIZE)=%ld\n",sysconf (_SC_PAGESIZE));

    // 将test.txt进行内存映射
    char *p = mmap(NULL,                   //映射区的起始地址是由系统自动分配
                   len,                    //需要映射区的大小(填写文件大小)
                   PROT_READ | PROT_WRITE, //映射区的保护形式既可读又可写
                   MAP_SHARED,             //共享，把对内存的访问复制到文件
                   fd,                     //需要映射的文件描述符
                   sysconf (_SC_PAGESIZE));//文件的偏移量 0 就是不需要偏移;如果需要偏移，是内存大小的倍数

    if(p == MAP_FAILED)
    {
        printf("mmap fail\n");

        return -1;

    }

    

    char *msg="teacher.wen gec guangzhou\n";

    //将字符串msg写入到映射区
    strncpy(p,msg,strlen(msg));

    //读取数据
    printf("p+30=%s\n",p+30);

    //解除内存映射
    munmap(p,len);

    //关闭文件
    close(fd);

    return 0;
}
