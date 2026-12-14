#include <stdio.h> //标准IO的头文件
#include <string.h>

#include <sys/types.h> //系统IO的头文件
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

typedef short WORD;
typedef int DWORD;
typedef long LONG;

typedef struct tagBITMAPFILEHEADER
{
    WORD bfType;      // 位图文件的类型，必须为BM(1-2字节）
    DWORD bfSize;     // 位图文件的大小，以字节为单位（3-6字节，低位在前）【*】
    WORD bfReserved1; // 位图文件保留字，必须为0(7-8字节）
    WORD bfReserved2; // 位图文件保留字，必须为0(9-10字节）
    DWORD bfOffBits;  // 位图数据的起始位置，以相对于位图（11-14字节，低位在前）
    // 文件头的偏移量表示，以字节为单位
} __attribute__((packed)) BITMAPFILEHEADER;

typedef struct tagBITMAPINFOHEADER
{
    DWORD biSize;    // 本结构所占用字节数（15-18字节）
    LONG biWidth;    // 位图的宽度，以像素为单位（19-22字节）【*】
    LONG biHeight;   // 位图的高度，以像素为单位（23-26字节）【*】
    WORD biPlanes;   // 目标设备的级别，必须为1(27-28字节）
    WORD biBitCount; // 每个像素所需的位数，必须是1（双色），（29-30字节）【*】
    // 4(16色），8(256色）16(高彩色)或24（真彩色）之一
    DWORD biCompression; // 位图压缩类型，必须是0（不压缩），（31-34字节）
    // 1(BI_RLE8压缩类型）或2(BI_RLE4压缩类型）之一
    DWORD biSizeImage;    // 位图的大小(其中包含了为了补齐列数是4的倍数而添加的空字节)，以字节为单位（35-38字节）
    LONG biXPelsPerMeter; // 位图水平分辨率，每米像素数（39-42字节）
    LONG biYPelsPerMeter; // 位图垂直分辨率，每米像素数（43-46字节)
    DWORD biClrUsed;      // 位图实际使用的颜色表中的颜色数（47-50字节）
    DWORD biClrImportant; // 位图显示过程中重要的颜色数（51-54字节）
} __attribute__((packed)) BITMAPINFOHEADER;

static int g_fd_lcd;

static unsigned int *g_pfb = NULL;

int lcd_open(void)
{

    // 打开LCD设备，该路径为/dev/fb0
    int g_fd_lcd = open("/dev/fb0", O_RDWR);

    if (g_fd_lcd < 0)
    {
        perror("open /dev/fb0");
        return -1;
    }

    g_pfb = mmap(NULL, 800 * 480 * 4, PROT_READ | PROT_WRITE, MAP_SHARED, g_fd_lcd, 0);

    if (g_pfb == MAP_FAILED)
    {
        perror("mmap");
        close(g_fd_lcd);
        return -1;
    }

    return 0;
}

int lcd_close(void)
{
    munmap(g_pfb, 800 * 480 * 4);

    close(g_fd_lcd);

    return 0;
}

void lcd_draw_point(int x, int y, unsigned int color)
{
    *(g_pfb + y * 800 + x) = color;
}

int lcd_draw_bmp(int x, int y, const char *bmp_path)
{

    int fd_bmp = open(bmp_path, O_RDONLY);

    // 位图的文件头
    BITMAPFILEHEADER bmp_head;

    // 位图的信息段
    BITMAPINFOHEADER bmp_info;

    // 读取位图的文件头
    read(fd_bmp, &bmp_head, sizeof(bmp_head));
    printf("位图文件的大小:%d bytes\n", bmp_head.bfSize);

    // 读取位图的信息段
    read(fd_bmp, &bmp_info, sizeof(bmp_info));
    printf("位图的尺寸：%d x %d\n", bmp_info.biWidth, bmp_info.biHeight);
    printf("位图的颜色深度：%d\n", bmp_info.biBitCount);

    int bmp_rgb_size = bmp_info.biWidth * bmp_info.biHeight * bmp_info.biBitCount / 8;

    unsigned char bmp_buf[bmp_rgb_size];

    unsigned char *pbmp = bmp_buf;

    // 读取所有的rgb数据
    int rt = read(fd_bmp, pbmp, bmp_rgb_size);
    printf("成功读取到rgb数据的字节数%d\n", rt);

    // 关闭bmp文件
    close(fd_bmp);

    // 定义位图显示的起始坐标和结束坐标
    int x_s = x;
    int y_s = y;
    int x_e = x_s + bmp_info.biWidth;
    int y_e = y_s + bmp_info.biHeight;

    // 记录当前显示的位置
    int x_pos, y_pos;
    int i = 0;
    unsigned int color;

    // 自下而上显示rgb每一行的数据
    for (y_pos = y_e - 1; y_pos >= y_s; y_pos--)
    {
        //printf("y_pos=%d\n", y_pos);
        // 从左到右显示
        for (x_pos = x_s; x_pos < x_e; x_pos++, i += 3)
        {
            //printf("x_pos=%d\n", x_pos);

            color = (pbmp[i + 2] << 16) | (pbmp[i + 1] << 8) | pbmp[i];

            lcd_draw_point(x_pos, y_pos, color);
        }
    }

    return 0;
}

int main(int argc, char **argv)
{

    // 打开lcd设备
    lcd_open();
    lcd_draw_bmp(0, 0, "1.bmp");
   // lcd_draw_bmp(100, 100, "04_400x240.bmp");

    lcd_close();

    return 0;
}