#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <string.h>
#include <fcntl.h>
#include <linux/fb.h>

int main(int argc, char **argv)
{
    // 打开LCD设备
    int fd_lcd = open("/dev/fb0", O_RDWR);

    if (fd_lcd < 0)
    {
        perror("open /dev/fb0");
        return -1;
    }

    struct fb_var_screeninfo info_var; // 可变属性
    ioctl(fd_lcd, FBIOGET_VSCREENINFO, &info_var);

    //获得当前系统所支持的显存大小
    unsigned long width = info_var.xres;
    unsigned long height = info_var.yres;
    unsigned long bpp = info_var.bits_per_pixel; // 32位
    unsigned long screen_size = width * height * bpp / 8;

    printf("width=%d height=%d bpp=%d\n", width, height, bpp);

    int *pfb = mmap(NULL,                   //映射区的起始地址是由系统自动分配
                    screen_size * 3,        //需要映射区的大小(填写文件大小)
                    PROT_READ | PROT_WRITE, //映射区的保护形式既可读又可写
                    MAP_SHARED,             //共享，把对内存的访问复制到文件
                    fd_lcd,                 //需要映射的文件描述符
                    0);                     //文件的偏移量 0 就是不需要偏移;如果需要偏移，是内存大小的倍数

    if (pfb == MAP_FAILED)
    {
        printf("mmap fail\n");

        return -1;
    }

    int i;

    for (i = 0; i < width * height; i++)
    {
        *(pfb + i) = 0xFF0000;
    }
    printf("set color 1 ok\n");

    //内存映射区偏移
    pfb += width * height;
    for (i = 0; i < width * height; i++)
    {
        *(pfb + i) = 0x00FF00;
    }
    printf("set color 2 ok\n");

    //内存映射区偏移
    pfb += width * height;
    for (i = 0; i < width * height; i++)
    {
        *(pfb + i) = 0x0000FF;
    }
    printf("set color 3 ok\n");

    while (1)
    {

        //设置可见区起始坐标(0,0)
        info_var.xoffset = 0;
        info_var.yoffset = 0;
        ioctl(fd_lcd, FBIOPAN_DISPLAY, &info_var);

        sleep(2);

        //设置可见区起始坐标(0,480)
        info_var.xoffset = 0;
        info_var.yoffset = 480;
        ioctl(fd_lcd, FBIOPAN_DISPLAY, &info_var);

        sleep(2);

        //设置可见区起始坐标(0,960)
        info_var.xoffset = 0;
        info_var.yoffset = 960;
        ioctl(fd_lcd, FBIOPAN_DISPLAY, &info_var);

        sleep(2);
    }

    //解除内存映射
    munmap(pfb, 800 * 480 * 4);

    //关闭LCD设备
    close(fd_lcd);

    return 0;
}