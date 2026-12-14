#include <stdio.h>//标准IO
#include<string.h>

#include <sys/types.h>//系统IO
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char const *argv[])
{
    // 打开LCD设备
    int fd_lcd = open("/dev/fb0", O_RDWR);
    if (fd_lcd < 0)
    {
        perror("open /dev/fb0");
        return -1;
    }

    char color_buf[800 * 480 * 4] = {0};
    // 对color_buf赋予像素点的颜色
    for (int i = 0; i < 800 * 480 * 4; i += 4)
    {
        //红色
        if(i<800*68*1*4)
        {
        color_buf[i] = 0;     // b
        color_buf[i + 1] = 0; // g
        color_buf[i + 2] = 255; // r
        color_buf[i + 3] = 0; // a
        }
        //橙色
        else if(i<800*68*2*4)
        {
        color_buf[i] = 0;     // b
        color_buf[i + 1] = 128; // g
        color_buf[i + 2] = 255; // r
        color_buf[i + 3] = 0; // a
        }
        //黄色
         else if(i<800*68*3*4)
        {
        color_buf[i] = 0;     // b
        color_buf[i + 1] = 255; // g
        color_buf[i + 2] = 255; // r
        color_buf[i + 3] = 0; // a
        }
        //绿色
         else if(i<800*68*4*4)
        {
        color_buf[i] = 0;     // b
        color_buf[i + 1] = 255; // g
        color_buf[i + 2] = 0; // r
        color_buf[i + 3] = 0; // a
        }
        //青色
         else if(i<800*68*5*4)
        {
        color_buf[i] = 255;     // b
        color_buf[i + 1] = 255; // g
        color_buf[i + 2] = 0; // r
        color_buf[i + 3] = 0; // a
        }
        //蓝色
         else if(i<800*68*6*4)
        {
        color_buf[i] = 128;     // b
        color_buf[i + 1] = 0; // g
        color_buf[i + 2] = 64; // r
        color_buf[i + 3] = 0; // a
        }

        //紫色
         else 
        {
        color_buf[i] = 255;     // b
        color_buf[i + 1] = 0; // g
        color_buf[i + 2] = 128; // r
        color_buf[i + 3] = 0; // a
        }


    }
    // 向LCD设备写入要显示的颜色
    write(fd_lcd, color_buf, 800 * 480 * 4);
    // 关闭LCD设备
    close(fd_lcd);
    return 0;
}
