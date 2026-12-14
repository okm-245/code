#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/mman.h> //mmap
#include <stdlib.h>
#include <string.h>

char bmp_buf[800 * 480 * 3] = {0};

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

int main(int argc, char **argv)
{
    // 打开/dev/fb0
    int fd_lcd = open("/dev/fb0", O_RDWR);

    if (fd_lcd < 0)
    {
        printf("open /dev/fb0 fail\n");
        return -1;
    }

    const char *bmp_tbl[] = {
        "1.bmp", "2.bmp"

    };

    char *rgb_buf = calloc(ARRAY_SIZE(bmp_tbl), 800 * 480 * 3);

    if (rgb_buf == NULL)
    {
        printf("calloc fail\n");

        return -1;
    }

    // 将所有bmp的rgb数据存储到申请到的堆空间
    int i;
    int fd_bmp;
    char *p = rgb_buf;

    for (i = 0; i < ARRAY_SIZE(bmp_tbl); i++)
    {
        fd_bmp = open(bmp_tbl[i], O_RDONLY);

        // 定位到RGB数据的开头
        lseek(fd_bmp, 54, SEEK_SET);

        // 读取该bmp的所有RGB的数据
        read(fd_bmp, p, 800 * 480 * 3);

        // 关闭bmp文件
        close(fd_bmp);

        p += 800 * 480 * 3;
    }

    // 将设备文件/dev/fb0映射到内存
    unsigned int *pfb = mmap(NULL,                   // 映射区的起始地址由系统自动分配
                             800 * 480 * 4,          // 映射内存的大小，往往填写文件的大小
                             PROT_READ | PROT_WRITE, // 映射区的保护形式，当前是可读可写
                             MAP_SHARED,             // 共享，把映射内存的数据同步到文件
                             fd_lcd,                 // 映射的文件描述符
                             0);                     // 文件的偏移量，0就不需要进行的偏移

    if (pfb == MAP_FAILED)
    {
        printf("mmap fail\n");

        return -1;
    }

    int x, y, j;

    p = rgb_buf;

    // speed控制图片流是速度，试试该值为1~10，感受图片流的速度变化
    int speed = 3;

    while (1)
    {
        for (j = 0; j < 480 * (ARRAY_SIZE(bmp_tbl) - 1); j += speed)
        {
            memcpy(bmp_buf, &p[800 * j * 3], 800 * 480 * 3);

            i = 0;

            for (y = 479; y >= 0; y--)
            {
                 for (x = 0; x < 800; x++, i += 3)
                {
                    // 对每个像素点进行赋值
                    *(pfb + y * 800 + x) = (bmp_buf[i + 2] << 16) | (bmp_buf[i + 1] << 8) | bmp_buf[i];
                }
            }
        }

        speed += 2;
        speed %= 10;
    }

    // 解除内存映射
    munmap(pfb, 800 * 480 * 4);

    // 关闭lcd设备文件
    close(fd_lcd);

    // 释放rgb_buf
    free(rgb_buf);

    return 0;
}