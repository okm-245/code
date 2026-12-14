#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <string.h>
#include <fcntl.h>
#include <linux/fb.h>

int main(int argc, char **argv) {
    int fd_lcd = open("/dev/fb0", O_RDWR);
    if (fd_lcd < 0) {
        perror("open /dev/fb0");
        return -1;
    }

    struct fb_var_screeninfo info_var;
    ioctl(fd_lcd, FBIOGET_VSCREENINFO, &info_var);

    unsigned long width = info_var.xres;
    unsigned long height = info_var.yres;
    unsigned long bpp = info_var.bits_per_pixel;
    unsigned long screen_size = width * height * bpp / 8;

    int *pfb = mmap(NULL, screen_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd_lcd, 0);
    if (pfb == MAP_FAILED) {
        printf("mmap fail\n");
        return -1;
    }

    // 假设正方形左上角坐标为 (100, 100)，边长为 50
    int start_x = 300;
    int start_y = 150;
    int side_length = 150;

    for (int y = start_y; y < start_y + side_length; y++) {
        for (int x = start_x; x < start_x + side_length; x++) {
            int index = y * width + x;
            *(pfb + index) = 0x00FF00;  // 绿色，您可以根据需要修改颜色值
        }
    }

    // 更新屏幕显示
    info_var.xoffset = 0;
    info_var.yoffset = 0;
    ioctl(fd_lcd, FBIOPAN_DISPLAY, &info_var);

    // 解除内存映射
    munmap(pfb, screen_size);

    // 关闭 LCD 设备
    close(fd_lcd);

    return 0;
}