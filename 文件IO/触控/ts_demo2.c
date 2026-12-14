#include <stdio.h> //标准IO的头文件
#include <string.h>

#include <sys/types.h> //系统IO的头文件
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <linux/input.h>

int main(int argc, char **argv)
{

    // 打开触摸屏设备
    int fd_ts = open("/dev/input/event0", O_RDWR);

    if (fd_ts < 0)
    {
        perror("open /dev/input/event0");
        return -1;
    }

    struct input_event ie;

    int len;
    int x, y;
    int x_press, y_press = 0;
    int sta_press = 0;

    while (1)
    {
        len = read(fd_ts, &ie, sizeof(ie));

        if (len <= 0)
        {
            perror("read ");
            return -1;
        }

        // 判断事件类型，绝对位置的事件
        if (ie.type == EV_ABS)
        {
            if (ie.code == ABS_X)
            {
                // 黑色边框屏幕需要转换（因为输出的分辨率为1024x600），蓝色边框的屏幕（触控IC跟前者不一样）不需要转换
                // printf("x=%d\n",ie.value);
                x = ie.value * 800 / 1024;
                printf("x=%d\n", x);
            }
            if (ie.code == ABS_Y)
            {
                // printf("y=%d\n",ie.value);
                y = ie.value * 480 / 600;
                printf("y=%d\n", y);
            }
        }

        // 判断事件的类型，按键事件
        if (ie.type == EV_KEY && ie.code == BTN_TOUCH)
        {

            if (ie.value && !sta_press)
            {
                sta_press = 1;

                x_press = x;
                y_press = y;
            }
            else
            {
                sta_press = 0;

                printf("x-x_press = %d\r\n", x - x_press);

                if (x - x_press > 100)
                {
                    printf("右滑\n");

                    // 切换下一张图片、切换下一首歌
                }

                if (x - x_press < -100)
                {
                    printf("左滑\n");

                    // 切换上一张图片、切换上一首歌
                }
                printf("y-y_press = %d\r\n", y - y_press);

                if (y - y_press > 100)
                {
                    printf("下滑\n");

                    // 切换下一张图片、切换下一首歌
                }

                if (y - y_press < -100)
                {
                    printf("上滑\n");

                    // 切换上一张图片、切换上一首歌
                }
            }
        }
    }

    return 0;
}