#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>
#include "jpeglib.h"

static char color_buf[800 * 480 * 4] = {0};
static char bmp_buf[800 * 480 * 3] = {0};

// 假设的函数，用于加载和显示 bmp 图片
void display_bmp_image(const char *image_path) {
    int fd_lcd;
    int fd_bmp;
    int i = 0, j = 0;

    // 以只读的方式，打开指定的 bmp 文件
    fd_bmp = open(image_path, O_RDONLY);
    if (fd_bmp < 0) {
        printf("open %s fail\n", image_path);
        return;
    }

    // 定位到 RGB 数据的起始位置(偏移文件头部 54 个字节)
    lseek(fd_bmp, 54, SEEK_SET);

    // 读取所有的 RGB 数据
    read(fd_bmp, bmp_buf, 800 * 480 * 3);

    // 不再使用该图片，就关闭
    close(fd_bmp);

    // 以可读可写的方式，打开 LCD 设备
    fd_lcd = open("/dev/fb0", O_RDWR);
    if (fd_lcd < 0) {
        printf("open lcd fail\n");
        return;
    }

    // 定位到显示的起始位置(偏移文件头部 0 个字节)
    lseek(fd_lcd, 0, SEEK_SET);

    // 向 LCD 设备写入要显示的数据
    for (i = 0, j = 0; i < 800 * 480 * 4; i += 4, j += 3) {
        color_buf[i] = bmp_buf[j];     // b
        color_buf[i + 1] = bmp_buf[j + 1]; // g
        color_buf[i + 2] = bmp_buf[j + 2]; // r
        color_buf[i + 3] = 0;     // a
    }
    for (i = 479; i >= 0; i--) {
        write(fd_lcd, color_buf, 800 * 480 * 4);
    }

    printf("Displaying image: %s\n", image_path);
}

int main(int argc, char **argv) {
    int fd_ts;
    unsigned int x, y;
    struct input_event buf;
    int current_image_index = 0;
    const char *image_paths[] = {"1.bmp", "2.bmp", "3.bmp", "4.bmp","5.bmp","6.bmp","7.bmp"};
    int num_images = sizeof(image_paths) / sizeof(image_paths[0]);

    // 打开触摸屏设备
    fd_ts = open("/dev/input/event0", O_RDWR);
    if (fd_ts < 0) {
        printf("open ts error\r\n");
        return -1;
    }

    while (1) {
        // 读取触摸屏设备的数据
        read(fd_ts, &buf, sizeof buf);

        // 如果是绝对坐标值的事件类型
        if (buf.type == EV_ABS) {
            if (buf.code == ABS_X) {
                x = buf.value * 800 / 1024;
                printf("x=%d\n", x);
            }

            if (buf.code == ABS_Y) {
                y = buf.value * 480 / 600;
                printf("y=%d\n", y);
            }
        }

        // 判断当前点击操作是否已经释放
        if (buf.type == EV_KEY && buf.code == BTN_TOUCH) {
            // 松开
            if (buf.value == 0) {
                if (x < 400) {
                    printf("left, release!\n");
                    current_image_index = (current_image_index - 1 + num_images) % num_images;
                    display_bmp_image(image_paths[current_image_index]);
                }

                if (x > 400) {
                    printf("right, release!\n");
                    current_image_index = (current_image_index + 1) % num_images;
                    display_bmp_image(image_paths[current_image_index]);
                }
            }
            // 按下
            else {
                if (x < 400) {
                    printf("left, down!\n");
                }

                if (x > 400) {
                    printf("right, down!\n");
                }
            }
        }
    }

    return 0;
}