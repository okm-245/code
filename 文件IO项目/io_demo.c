#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/mman.h>
#include <string.h>
#include <linux/input.h>
#include <time.h>
#include "font.h"
#include "lcd.h"

#define MOVIE_PATH "/tmp/fifo"
#define LCD_WIDTH 800
#define LCD_HEIGHT 480
#define RGB(r, g, b) ((r << 16) | (g << 8) | b)
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))
// 定义全局变量
unsigned int *plcd = NULL;
int position[700][480];
int win_black, win_white, win;
static int fifo_fd;
static char movie_cmd_buf[256] = {0};
static char mp4_buf[256] = {0};

int movie_flag = 1;


// 函数声明
void display(int color, int x, int y);
int lcd_init();
int dis_pic(char *pic);
void lineation();
void background();
void black(int a, int b);
void white(int a, int b);
int get_ev(int *x, int *y);
void local_init();
void judge();
void restartGame();

int menu_main_func(void);
// 定义位图文件头结构体
typedef short WORD;
typedef int DWORD;
typedef long LONG;

typedef struct tagBITMAPFILEHEADER
{
    WORD bfType;
    DWORD bfSize;
    WORD bfReserved1;
    WORD bfReserved2;
    DWORD bfOffBits;
} __attribute__((packed)) BITMAPFILEHEADER;

// 定义位图信息头结构体
typedef struct tagBITMAPINFOHEADER
{
    DWORD biSize;
    LONG biWidth;
    LONG biHeight;
    WORD biPlanes;
    WORD biBitCount;
    DWORD biCompression;
    DWORD biSizeImage;
    LONG biXPelsPerMeter;
    LONG biYPelsPerMeter;
    DWORD biClrUsed;
    DWORD biClrImportant;
} __attribute__((packed)) BITMAPINFOHEADER;

// 全局变量，指向帧缓冲内存的指针
static int *g_pfb;
// 全局变量，LCD 设备文件描述符
static int g_fd_lcd;

struct input_event buf;

// 界面结构体
typedef struct _menu_t
{
    const char *name;       // 菜单名字
    int (*fun)(void);       // 菜单执行功能函数
    struct _menu_t *parent; // 父菜单
    struct _menu_t *child;  // 子菜单

} menu_t;

// 打开 LCD 设备
int lcd_open()
{
    // 以可读可写方式打开 /dev/fb0
    g_fd_lcd = open("/dev/fb0", O_RDWR);
    if (g_fd_lcd < 0)
    {
        // 打开失败打印错误信息
        printf("open lcd fail\n");
        return -1;
    }
    // 将 /dev/fb0 映射到内存
    g_pfb = mmap(NULL, 800 * 480 * 4, PROT_READ | PROT_WRITE, MAP_SHARED, g_fd_lcd, 0);
    if (g_pfb == MAP_FAILED)
    {
        // 映射失败打印错误信息
        printf("mmap fail\n");
        return -1;
    }
    return 0;
}

// 关闭 LCD 设备
void lcd_close()
{
    // 解除内存映射
    if (g_pfb)
        munmap(g_pfb, 800 * 480 * 4);
    // 关闭 LCD 设备文件描述符
    if (g_fd_lcd > 0)
        close(g_fd_lcd);
}

// 在指定坐标绘制一个像素点
void lcd_draw_point(int x, int y, unsigned int color)
{
    // printf("开始绘制像素点\n");
    *(g_pfb + y * 800 + x) = color;
}

// 在指定位置绘制位图
int lcd_draw_bmp(int x, int y, const char *path_name, int up)
{
    int fd_bmp;
    // 以只读方式打开位图文件
    fd_bmp = open(path_name, O_RDONLY);
    if (fd_bmp < 0)
    {
        // 打开失败打印错误信息
        printf("open %s fail\n", path_name);
        return -1;
    }
    // 读取位图文件头
    BITMAPFILEHEADER file_head;
    read(fd_bmp, &file_head, sizeof(file_head));
    // 打印位图文件大小
    printf("位图文件大小:%d\n", file_head.bfSize);
    // 读取位图信息头
    BITMAPINFOHEADER info_head;
    read(fd_bmp, &info_head, sizeof(info_head));
    // 打印位图尺寸和色深
    printf("位图的尺寸[%d x %d]\n", info_head.biWidth, info_head.biHeight);
    printf("位图的色深%d\n", info_head.biBitCount);
    // 定义位图显示的起始和结束坐标
    int x_s = x;
    int y_s = y;
    int x_e = x_s + info_head.biWidth;
    int y_e = y_s + info_head.biHeight;
    // 计算位图 RGB 数据大小
    int bmp_rgb_size = info_head.biWidth * info_head.biHeight * 3;
    // 定义存储位图 RGB 数据的缓冲区
    unsigned char bmp_buf[bmp_rgb_size];
    // 读取 RGB 数据到缓冲区
    read(fd_bmp, bmp_buf, bmp_rgb_size);
    // 打印成功读取的字节数
    printf("成功读取到RGB数据，总共读取到%d字节\n", bmp_rgb_size);
    // 关闭位图文件
    close(fd_bmp);
    int x_pos, y_pos;
    int color;

    if (up == 1)
    {
        // 自上而下绘制位图的每一行像素数据，但方向与自下而上一致
        for (y_pos = y_s; y_pos < y_e; y_pos++)
        {
            for (x_pos = x_s; x_pos < x_e; x_pos++)
            {
                int reversed_y_pos = y_e - 1 - y_pos;
                int index = (x_pos - x_s) * 3 + reversed_y_pos * info_head.biWidth * 3;
                int blue = bmp_buf[index];
                int green = bmp_buf[index + 1];
                int red = bmp_buf[index + 2];
                color = (red << 16) | (green << 8) | blue;
                lcd_draw_point(x_pos, y_pos, color);
            }
        }
    }
    else
    {
        // 自下而上绘制位图的每一行像素数据
        for (y_pos = y_e - 1; y_pos >= y_s; y_pos--)
        {
            for (x_pos = x_s; x_pos < x_e; x_pos++)
            {
                int blue = bmp_buf[(x_pos - x_s) * 3 + (y_e - 1 - y_pos) * info_head.biWidth * 3];
                int green = bmp_buf[(x_pos - x_s) * 3 + (y_e - 1 - y_pos) * info_head.biWidth * 3 + 1];
                int red = bmp_buf[(x_pos - x_s) * 3 + (y_e - 1 - y_pos) * info_head.biWidth * 3 + 2];
                color = (red << 16) | (green << 8) | blue;
                lcd_draw_point(x_pos, y_pos, color);
            }
        }
    }

    return 0;
}

// 缩略图绘制bmp
int lcd_draw_bmp_scale(int x, int y, const char *pathname)
{
    int fd_bmp = open(pathname, O_RDONLY);
    if (fd_bmp < 0)
    {
        printf("bmp open fail\n");
        close(fd_bmp);
        return -1;
    }

    BITMAPFILEHEADER file_head;
    read(fd_bmp, &file_head, sizeof(BITMAPFILEHEADER));

    BITMAPINFOHEADER info_file;
    read(fd_bmp, &info_file, sizeof(BITMAPINFOHEADER));

    printf("图片尺寸： %d x %d\n", info_file.biHeight, info_file.biWidth);
    printf("图片位深：%d\n", info_file.biBitCount);

    if (info_file.biBitCount != 24 && info_file.biBitCount != 32)
    {
        printf("不支持的位深\n");
        close(fd_bmp);
        return -1;
    }

    float x_scale = 1;
    float y_scale = 1;
    int x_bmp = 800;
    int y_bmp = 480;

    x_scale = (float)350 / info_file.biWidth;
    y_scale = (float)200 / info_file.biHeight;
    x_bmp = info_file.biWidth * x_scale;
    y_bmp = info_file.biHeight * y_scale;

    int x_s = x;
    int y_s = y;
    int x_e = x_s + x_bmp;
    int y_e = y_s + y_bmp;

    int bmp_rgb_size = info_file.biHeight * info_file.biWidth * (info_file.biBitCount / 8);
    unsigned char *bmp_rgb_buf = (unsigned char *)malloc(bmp_rgb_size);
    if (bmp_rgb_buf == NULL)
    {
        printf("内存分配失败\n");
        close(fd_bmp);
        return -1;
    }

    lseek(fd_bmp, file_head.bfOffBits, SEEK_SET);
    read(fd_bmp, bmp_rgb_buf, bmp_rgb_size);
    close(fd_bmp);

    int x_pos, y_pos;
    int red, green, blue, alpha;
    unsigned int color;

    for (y_pos = y_e - 1; y_pos >= y_s; y_pos--)
    {
        for (x_pos = x_s; x_pos < x_e; x_pos++)
        {
            int x_src = (x_pos - x_s) / x_scale;
            int y_src = (y_pos - y_s) / y_scale;
            y_src = info_file.biHeight - 1 - y_src;

            if (x_src >= info_file.biWidth || y_src >= info_file.biHeight)
                continue;

            int offset = (y_src * info_file.biWidth + x_src) * (info_file.biBitCount / 8);

            blue = bmp_rgb_buf[offset];
            green = bmp_rgb_buf[offset + 1];
            red = bmp_rgb_buf[offset + 2];

            color = (red << 16) | (green << 8) | blue;

            lcd_draw_point(x_pos, y_pos, color);
        }
    }
    free(bmp_rgb_buf);
    return 0;
}

// 背景透化
int lcd_draw_bmp2(int x, int y, const char *path_name)
{
    int fd_bmp;
    // 以只读方式打开位图文件
    fd_bmp = open(path_name, O_RDONLY);
    if (fd_bmp < 0)
    {
        // 打开失败打印错误信息
        printf("open %s fail\n", path_name);
        return -1;
    }
    // 读取位图文件头
    BITMAPFILEHEADER file_head;
    read(fd_bmp, &file_head, sizeof(file_head));
    // 读取位图信息头
    BITMAPINFOHEADER info_head;
    read(fd_bmp, &info_head, sizeof(info_head));
    // 定义位图显示的起始和结束坐标
    int x_s = x;
    int y_s = y;
    int x_e = x_s + info_head.biWidth;
    int y_e = y_s + info_head.biHeight;
    // 计算位图 RGB 数据大小
    int bmp_rgb_size = info_head.biWidth * info_head.biHeight * 3;
    // 定义存储位图 RGB 数据的缓冲区
    unsigned char bmp_buf[bmp_rgb_size];
    // 读取 RGB 数据到缓冲区
    read(fd_bmp, bmp_buf, bmp_rgb_size);
    // 关闭位图文件
    close(fd_bmp);

    // 自下而上绘制位图的每一行像素数据
    for (int y_pos = y_e - 1; y_pos >= y_s; y_pos--)
    {
        for (int x_pos = x_s; x_pos < x_e; x_pos++)
        {
            int blue = bmp_buf[(x_pos - x_s) * 3 + (y_e - 1 - y_pos) * info_head.biWidth * 3];
            int green = bmp_buf[(x_pos - x_s) * 3 + (y_e - 1 - y_pos) * info_head.biWidth * 3 + 1];
            int red = bmp_buf[(x_pos - x_s) * 3 + (y_e - 1 - y_pos) * info_head.biWidth * 3 + 2];
            int color = (red << 16) | (green << 8) | blue;
            // 检查颜色是否为白色，如果是，则跳过绘制
            if (color != 0xFFFFFF)
            {
                lcd_draw_point(x_pos, y_pos, color);
            }
        }
    }

    return 0;
}

// 填充函数
void lcd_fill(int x, int y, int width, int height, unsigned int color)
{
    int x_s = x;
    int y_s = y;
    int x_e = x + width;
    int y_e = y + height;

    if (x_e > LCD_WIDTH)
        x_e = LCD_WIDTH;

    if (y_e > LCD_HEIGHT)
        y_e = LCD_HEIGHT;

    for (y = y_s; y < y_e; y++)
    {
        for (x = x_s; x < x_e; x++)
        {
            lcd_draw_point(x, y, color);
        }
    }
}

// 打开触摸屏设备
int ts_read(int *x, int *y, int *sta)
{
    // 打开触摸屏设备
    int fd_ts = open("/dev/input/event0", O_RDONLY);
    if (fd_ts < 0)
        return -1;

    struct input_event buf;

    while (1)
    {
        read(fd_ts, &buf, sizeof(buf));

        // 绝对坐标值的事件
        if (buf.type == EV_ABS)
        {
            if (buf.code == ABS_X)
            {
                *x = buf.value * 800 / 1024;
                printf("x=%d\n", *x);
            }

            if (buf.code == ABS_Y)
            {
                *y = buf.value * 480 / 600;
                printf("y=%d\n", *y);
            }
        }

        // 模拟按键的事件，就能够知道触摸屏的按压状态
        if (buf.type == EV_KEY && buf.code == BTN_TOUCH)
        {
            *sta = buf.value;
            break;
        }
    }

    return 0;
}

// LCD 屏初始化函数
int lcd_init()
{
    int fd = open("/dev/fb0", O_RDWR);
    if (fd == -1)
    {
        perror("open error");
        return -1;
    }
    plcd = mmap(NULL, 800 * 480 * 4, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    return 0;
}

// 显示图片函数
int dis_pic(char *pic)
{
    int fd = open(pic, O_RDONLY);
    if (fd == -1)
    {
        perror("open error");
        return -2;
    }

    int width, height;
    short depth;
    lseek(fd, 0x12, SEEK_SET);
    read(fd, &width, 4);
    read(fd, &height, 4);
    lseek(fd, 0x1c, SEEK_SET);
    read(fd, &depth, 2);

    int padding = (4 - (width * depth / 8) % 4) % 4;
    unsigned char color_buf[height * (width * depth / 8 + padding)];
    char color_a = 0, color_r, color_g, color_b;
    unsigned int color;
    char *p = color_buf;
    lseek(fd, 0x36, SEEK_SET);
    int bytesRead;
    while ((bytesRead = read(fd, color_buf, height * (width * depth / 8 + padding))) != height * (width * depth / 8 + padding))
    {
        if (bytesRead == -1)
        {
            perror("read error");
            close(fd);
            return -2;
        }
    }

    for (int i = height - 1; i >= 0; i--)
    {
        for (int j = 0; j < width; j++)
        {
            color_b = *p++;
            color_g = *p++;
            color_r = *p++;
            if (depth == 32)
            {
                color_a = *p++;
            }
            color = color_a << 24 | color_r << 16 | color_g << 8 | color_b;
            display(color, j, i);
        }
        p += padding;
    }
    close(fd);
    return 0;
}

// 画棋盘背景色函数
void background()
{
    for (int i = 0; i < 480; i++)
    {
        for (int j = 0; j < 800; j++)
        {
            display(0x8B4513, j, i);
        }
    }
}

// 落子黑棋函数
void black(int a, int b)
{
    for (int j = 0; j <= 800; j++)
    {
        for (int i = 0; i <= 480; i++)
        {
            if ((j - a) * (j - a) + (i - b) * (i - b) <= 18 * 18)
            {
                display(0x0, j, i);
            }
        }
    }
}

// 落子白棋函数
void white(int a, int b)
{
    for (int j = 0; j <= 800; j++)
    {
        for (int i = 0; i <= 480; i++)
        {
            if ((j - a) * (j - a) + (i - b) * (i - b) <= 18 * 18)
            {
                display(0xffffff, j, i);
            }
        }
    }
}

// 棋盘上各点初始化函数
void local_init()
{
    for (int i = 40; i < 480; i += 40)
    {
        for (int j = 40; j < 700; j += 40)
        {
            position[j][i] = 0;
        }
    }
}

// 判断是否胜利函数
void judge()
{
    int blackWins = 0;
    int whiteWins = 0;
    for (int i = 40; i < 480; i += 40)
    {
        for (int j = 40; j < 700; j += 40)
        {
            int piece = position[j][i];
            if (piece != 0)
            {
                // 水平方向
                if (position[j][i + 40] == piece && position[j][i + 80] == piece && position[j][i + 120] == piece && position[j][i + 160] == piece)
                {
                    if (piece == 2)
                    {
                        blackWins = 1;
                    }
                    else
                    {
                        whiteWins = 1;
                    }
                    break;
                }
                // 垂直方向
                if (position[j + 40][i] == piece && position[j + 80][i] == piece && position[j + 120][i] == piece && position[j + 160][i] == piece)
                {
                    if (piece == 2)
                    {
                        blackWins = 1;
                    }
                    else
                    {
                        whiteWins = 1;
                    }
                    break;
                }
                // 对角线方向
                if (position[j + 40][i + 40] == piece && position[j + 80][i + 80] == piece && position[j + 120][i + 120] == piece && position[j + 160][i + 160] == piece)
                {
                    if (piece == 2)
                    {
                        blackWins = 1;
                    }
                    else
                    {
                        whiteWins = 1;
                    }
                    break;
                }
                // 添加另一条对角线判断
                if (position[j - 40][i + 40] == piece && position[j - 80][i + 80] == piece && position[j - 120][i + 120] == piece && position[j - 160][i + 160] == piece)
                {
                    if (piece == 2)
                    {
                        blackWins = 1;
                    }
                    else
                    {
                        whiteWins = 1;
                    }
                    break;
                }
            }
        }
        if (blackWins || whiteWins)
        {
            break;
        }
    }
    if (blackWins)
    {
        lcd_draw_bmp2(0, 0, "pic/game/black_wins.bmp");
        // 关闭触摸屏输入
        int touch_fd = open("/dev/input/event0", O_RDONLY | O_NONBLOCK);
        if (touch_fd != -1)
        {
            fcntl(touch_fd, F_SETFL, fcntl(touch_fd, F_GETFL) & ~O_NONBLOCK);
            close(touch_fd);
        }
        // 等待 3 秒
        sleep(3);
        // 退回到主页面
        restartGame();
    }
    else if (whiteWins)
    {
        lcd_draw_bmp2(0, 0, "pic/game/white_wins.bmp");
        // 关闭触摸屏输入
        int touch_fd = open("/dev/input/event0", O_RDONLY | O_NONBLOCK);
        if (touch_fd != -1)
        {
            fcntl(touch_fd, F_SETFL, fcntl(touch_fd, F_GETFL) & ~O_NONBLOCK);
            close(touch_fd);
        }
        // 等待 3 秒
        sleep(3);

        restartGame();
    }
}

// 打开触摸屏，获取屏幕信息函数
int get_ev(int *x, int *y)
{
    // 打开触摸屏设备文件
    int fd = open("/dev/input/event0", O_RDONLY);
    if (fd == -1)
    {
        perror("open error");
        return -1;
    }
    struct input_event ev;
    int x1, y1, num = 0, flag = 0;
    while (1)
    {
        // 读取触摸屏事件
        read(fd, &ev, sizeof(ev));
        if (ev.type == EV_ABS)
        {
            // 处理横坐标事件
            if (ev.code == 0)
            {
                x1 = ev.value * 800 / 1024;
            }
            else
            {
                // 处理纵坐标事件
                y1 = ev.value * 480 / 600;
            }
        }
        if (ev.type == EV_KEY && ev.code == 330 && ev.value == 1)
        {
            // 记录按下时的坐标
            *x = x1;
            *y = y1;
        }
        if (ev.type == EV_KEY && ev.code == 330 && ev.value == 0)
        {
            // 判断松开时的坐标是否与按下时一致
            if (*x == x1 && *y == y1)
            {
                if (num == 0)
                {
                    // 绘制棋盘背景色
                    background();
                    // 绘制棋盘格
                    // lineation();
                    dis_pic("pic/game/fiarc1.bmp");
                    lcd_draw_bmp2(720, 10, "pic/game/close.bmp");

                    num++;
                }
                else if (num == 1)
                {
                    for (int i = 40; i < 480; i += 40)
                    {
                        for (int j = 40; j < 700; j += 40)
                        {
                            // 判断是否在合法落子位置且该位置为空、当前下棋方为黑棋
                            if ((x1 - j) * (x1 - j) + (y1 - i) * (y1 - i) <= 18 * 18 && flag == 0 && position[j][i] == 0)
                            {

                                lcd_fill(720, 175, 50, 90, RGB(231, 227, 224));
                                lcd_draw_string("白", 720, 175, 0x000000, 36);
                                lcd_draw_string("棋", 720, 220, 0x000000, 36);
                                // 落黑棋
                                black(j, i);
                                flag += 1;
                                position[j][i] = 2;
                                // 判断是否胜利
                                judge();
                            }
                            else if ((x1 - j) * (x1 - j) + (y1 - i) * (y1 - i) <= 18 * 18 && flag == 1 && position[j][i] == 0)
                            {
                                lcd_fill(720, 175, 50, 90, RGB(231, 227, 224));
                                lcd_draw_string("黑", 720, 175, 0x000000, 36);
                                lcd_draw_string("棋", 720, 220, 0x000000, 36);
                                // 落白棋
                                white(j, i);
                                flag -= 1;
                                position[j][i] = 1;
                                // 判断是否胜利
                                judge();
                            }
                        }
                        if (win != 0)
                        {
                            num++;
                            win = 0;
                            // 初始化棋盘各点状态
                            local_init();
                            flag = 0;
                            break;
                        }
                    }
                }
                else if (num == 2)
                {
                    dis_pic("reload.bmp");
                    num++;
                }
                else if (num == 3)
                {
                    dis_pic("bigan.bmp");
                    num = 0;
                }
            }
            // 判断是否点击指定位置返回主页面
            if (x1 > 720 && x1 < 800 && y1 > 0 && y1 < 100)
            {
                return menu_main_func();
            }
        }
    }
    // 关闭触摸屏设备文件
    close(fd);
    return 0;
}

// 进度条
int loading(void)
{
    lcd_draw_bmp(0, 0, "pic/game/qi.bmp", 0);
    // sleep(1);
    int x;
    int y;
    // 进度条
    x = 0;
    y = 470;
    while (x < LCD_WIDTH)
    {
        lcd_fill(x, y, 10, 10, RGB(255, 255, 255));
        x += 10;
        usleep(20 * 1000);
    }

    return 0;
}

// 对应像素点画规定颜色函数
void display(int color, int x, int y)
{
    if (x >= 0 && x < 800 && y >= 0 && y < 480)
    {
        *(plcd + (800 * y + x)) = color;
    }
}

// 结束后重新开始
void restartGame()
{
    int x, y;

    local_init();
    get_ev(&x, &y);
}

// 五子棋游戏主函数
void playGoGame()
{
    int x, y;
    if (lcd_init() == -1)
    {
        printf("LCD initialization failed.\n");
        return;
    }
    dis_pic("pic/game/qi.bmp");
    loading();
    lcd_draw_bmp(0, 0, "pic/game/qi2.bmp", 0);
    local_init();
    get_ev(&x, &y);
}

char color_buf[800 * 480 * 4] = {0};

unsigned int *g_fb = NULL;

// 获点操作
unsigned int lcd_read_point(int x, int y)
{
    // printf("像素点绘制开始\n");
    int color;
    color = *(g_pfb + y * 800 + x);
    // printf("像素点绘制成功\n");
    return color;
}

font *g_font = NULL;

// 字体
int lcd_font_select(const char *pathname)
{
    if (pathname == NULL)
    {
        printf("字体路径参数为NULL\n");

        return -1;
    }

    if (access(pathname, F_OK) == -1)
    {
        printf("%s 不存在\n", pathname);

        return -1;
    }

    // 若以前加载过字体，卸载字体
    if (g_font)
    {
        fontUnload(g_font);
        g_font = NULL;
    }

    // 加载字体
    g_font = fontLoad((char *)pathname);

    if (g_font == NULL)
    {
        printf("加载 %s 失败\n", pathname);

        return -1;
    }

    return 0;
}

int is_utf8_chinese(char ch)
{
    return (ch & 0xE0) == 0xE0; // 判断是否是UTF-8中文字符的第一个字节
}

int is_utf8_english(char ch)
{
    return (ch & 0x80) == 0x00; // 判断是否是UTF-8英文字符的字节
}

int utf8_strlen(const char *str, unsigned int *cn_total, unsigned int *en_total)
{
    int len = 0;
    int i = 0;

    while (str[i] != '\0')
    {
        if (is_utf8_chinese(str[i]))
        {
            len += 3; // 中文字符占三个字节
            i += 3;
            (*cn_total)++;
        }
        else if (is_utf8_english(str[i]))
        {
            len++; // 英文字符占一个字节
            i++;
            (*en_total)++;
        }
    }

    return len;
}

int lcd_draw_string(const char *str, int x, int y, unsigned int color, unsigned int font_size)
{
    if (g_font == NULL)
    {
        printf("目前还没有加载字体，无法显示...\n");
        return -1;
    }
    // printf("进入字体显示函数\n");

    unsigned int cn_total = 0, en_total = 0;

    // 获取汉字数量、英文及符号等数量
    int len = utf8_strlen(str, &cn_total, &en_total);
    printf("[lcd_draw_string] len = %d\n", len);
    printf("[lcd_draw_string] cn_total = %d, en_total=%d\n", cn_total, en_total);

    // printf("数量加载成功\n");

    // 字体大小的设置
    fontSetSize(g_font, font_size);

    unsigned int bitmap_draw_board_width = cn_total * font_size + en_total * font_size / 2;
    unsigned int bitmap_draw_board_height = font_size;

    printf("[lcd_draw_string] bitmap_draw_board_width=%d\n", bitmap_draw_board_width);
    printf("[lcd_draw_string] bitmap_draw_board_height=%d\n", bitmap_draw_board_height);

    // 创建一个画板（点阵图）
    // 画板宽、高，色深32位色即4字节
    bitmap *bm = createBitmap(bitmap_draw_board_width,
                              bitmap_draw_board_height,
                              4);

    // printf("画板绘制成果\n");

    // 设置画板底色
    int bm_x_s = x, bm_y_s = y;
    int bm_x_e = x + bitmap_draw_board_width;
    int bm_y_e = y + bitmap_draw_board_height;
    int bm_x, bm_y;

    unsigned int *p = (unsigned int *)bm->map;
    // printf("画板地址映射\n");

    // 获取指定区域的颜色块

    for (bm_y = bm_y_s; bm_y < bm_y_e; bm_y++)
    {
        for (bm_x = bm_x_s; bm_x < bm_x_e; bm_x++)
        {
            *p = lcd_read_point(bm_x, bm_y);

            p++;
        }
    }
    // printf("颜色块获取成功\n");

    // 将字体写到点阵图上
    // f:操作的字库
    // 0,0:字体在画板中的起始位置
    // str:显示的内容
    // getColor(0,100,100,100):字体颜色
    // 默认为0
    fontPrint(g_font, bm, 0, 0, (char *)str, color, 0);
    // printf("字体写入\n");

    // 把字体框输出到LCD屏幕上
    // g_fb:mmap后内存映射首地址
    // x,y:画板显示的起始位置
    // bm:画板
    show_font_to_lcd(g_pfb, x, y, bm);
    printf("字体显示\n");

    // 销毁画板
    destroyBitmap(bm);
    printf("画板销毁\n");

    return 0;
}


// 0、打开管道文件，让命令得以从此管道输入
int open_mplayer_fifo(void)
{
    // 0.判断文件是否存在
    // 存在   -->  0  --> 假  -->if的内容不执行
    // 不存在 --> -1  --> 真  -->if的内容执行
    if (access(MOVIE_PATH, F_OK) == -1)
    {
        // 1.创建管道文件c
        int ret = mkfifo(MOVIE_PATH, 0777);
        if (ret == -1)
        {
            printf("mkfifo error!\n");
            return 0;
        }
    }

    // 2.访问管道文件
    fifo_fd = open(MOVIE_PATH, O_RDWR);
    if (fifo_fd < 0)
    {
        printf("open fifo error!\n");
        return 0;
    }

    return 0;
}

// 0、关闭管道
void close_mplayer_fifo(void)
{
    close(fifo_fd);
}

// 1、播放视频
int start_movie(int movie_x, int movie_y, int movie_wide, int movie_high, char *movie_path)
{
    bzero(movie_cmd_buf, sizeof(movie_cmd_buf)); // 清0
    sprintf(movie_cmd_buf, "mplayer -slave -quiet -input file=%s -geometry %d:%d -zoom -x %d -y %d %s &",
            MOVIE_PATH, movie_x, movie_y, movie_wide, movie_high, movie_path);
    system(movie_cmd_buf);
    return 0;
}

// 2、视频音量
void adjust_movie_volume(int movie_volume_num)
{
    bzero(movie_cmd_buf, sizeof(movie_cmd_buf));
    sprintf(movie_cmd_buf, "volume %d\n", movie_volume_num); // -12到12
    write(fifo_fd, movie_cmd_buf, strlen(movie_cmd_buf));
}

// 3、视频快进、快退
void movie_forward_behind(int movie_fw_bh_num)
{
    bzero(movie_cmd_buf, sizeof(movie_cmd_buf));
    sprintf(movie_cmd_buf, "seek %d\n", movie_fw_bh_num); // 比如：负整数就是后退， 正整数快进
    write(fifo_fd, movie_cmd_buf, strlen(movie_cmd_buf));
}

// 4、视频暂停/继续
void stop_movie(void)
{
    bzero(movie_cmd_buf, sizeof(movie_cmd_buf));
    strcpy(movie_cmd_buf, "pause\n");
    write(fifo_fd, movie_cmd_buf, strlen(movie_cmd_buf));
}

// 5、视频静音设置1为静音开启，0为关闭
void mute_movie(int mute_num)
{
    bzero(movie_cmd_buf, sizeof(movie_cmd_buf));
    sprintf(movie_cmd_buf, "mute %d\n", mute_num);
    write(fifo_fd, movie_cmd_buf, strlen(movie_cmd_buf));
}

// 6、视频退出
int quit_movie()
{
    bzero(movie_cmd_buf, sizeof(movie_cmd_buf));
    strcpy(movie_cmd_buf, "quit 0\n");
    write(fifo_fd, movie_cmd_buf, strlen(movie_cmd_buf));
    return 0;
}

// 视频播放函数
void video_play(void)
{
    // 1、打开视频控制管道文件
    open_mplayer_fifo();

    // 2、
    while (1)
    {
        // a、填写要控制的命令
        printf("请输入要控制的命令:\n");
        printf("1、播放视频\n");
        printf("2、视频音量控制\n");
        printf("3、视频快进快退控制\n");
        printf("4、暂停/继续播放\n");
        printf("5、静音/放音\n");
        printf("6、退出视频\n");

        // b、执行命令
        int cmd = 0;
        char buf[1024] = {"1.mp4"};
        int a;

        scanf("%d", &cmd);
        while (getchar() != '\n')
            ;

        switch (cmd)
        {
        case 1:
            // bzero(buf, sizeof(buf));
            // printf("请输入要播放的视频:\n");
            // scanf("%s", buf);
            while (getchar() != '\n')
                ;

            start_movie(0, 0, 800, 480, buf);
            break;

        case 2:
            printf("请输入音量:\n");
            scanf("%d", &a);
            while (getchar() != '\n')
                ;
            adjust_movie_volume(a);
            break;
        case 3:
            printf("请输入快进/快退的数值:\n");
            scanf("%d", &a);
            while (getchar() != '\n')
                ;
            movie_forward_behind(a);
            break;
        case 4:
            // 静音
            stop_movie();
            break;
        case 5:
            printf("请输入静音状态(1 为静音开启,0 为关闭）:\n");
            scanf("%d", &a);
            while (getchar() != '\n')
                ;
            mute_movie(a);
            break;
        case 6:
            quit_movie();
            goto exit_system_label;
        }
    }
exit_system_label:
    // 3、打关闭视频控制管道文件
    close_mplayer_fifo();
}


menu_t menu_startup; // 开机

menu_t menu_pass; // 锁屏

menu_t menu_login; // 登陆

menu_t menu_main; // 主菜单

// 开机功能
int menu_startup_func(void)
{
    // 显示初始界面
    // lcd_draw_bmp(0, 0, "open/0.bmp", 0);

    // 进度条显示

    const char *bmp_tbl[] = {
        "pic/open/1.bmp",
        "pic/open/2.bmp",
        "pic/open/3.bmp",
        "pic/open/4.bmp",
        "pic/open/5.bmp",
        "pic/open/6.bmp",
        "pic/open/7.bmp",

    };
    for (int i = 0; i < 7; i++)
    {
        lcd_draw_bmp(0, 0, bmp_tbl[i], 0);
        usleep(500 * 1000);
    }

    return 0;
}

// 锁屏界面功能
int menu_pass_func(void)
{
    lcd_draw_bmp(0, 0, "pic/b.bmp", 0);
    int fd_ts = open("/dev/input/event0", O_RDONLY);
    if (fd_ts < 0)
    {
        perror("open /dev/input/event0");
        return -1;
    }
    int x, y;
    int x_press, y_press;
    int sta_press = 0;
    while (1)
    {
        read(fd_ts, &buf, sizeof(buf));
        if (buf.type == EV_ABS)
        {
            if (buf.code == ABS_X)
            {
                x = buf.value * 800 / 1024;
            }
            if (buf.code == ABS_Y)
            {
                y = buf.value * 480 / 600;
            }
        }
        if (buf.type == EV_KEY && buf.code == BTN_TOUCH)
        {
            if (buf.value && !sta_press)
            {
                sta_press = 1;
                x_press = x;
                y_press = y;
            }
            else
            {
                sta_press = 0;
                if (y - y_press > 100)
                {
                    // 上滑解锁，进入登录界面
                    close(fd_ts);
                    return 1;
                }
                if (y - y_press < -100)
                {
                    // 下滑返回
                    lcd_draw_bmp(0, 0, "b.bmp", 0);
                    close(fd_ts);
                    return 0;
                }
            }
        }
    }
}

// 登陆界面功能
int menu_login_func(void)
{
    struct input_event buf;

    int x, y;
    int x_press, y_press;
    int sta_press = 0;

    // 打开触摸屏设备
    int fd_ts = open("/dev/input/event0", O_RDONLY);

    if (fd_ts < 0)
    {
        perror("open /dev/input/event0");
        return -1;
    }

    // 打开LCD设备
    int rt = lcd_open("/dev/fb0");

    if (rt < 0)
    {
        perror("open /dev/fb0");

        return -1;
    }
    int circle_rs = 4, circle_spg = 4;
    // 显示密码登录图片
    lcd_draw_bmp(0, 0, "pic/sp.bmp", 0);

    char pass_buf[6] = {'1', '2', '3', '5', '8', '9'};

    char pass_cur[6] = {0};

    int pass_cnt = 0;

    int i;

    while (1)
    {

        read(fd_ts, &buf, sizeof(buf));

        // 绝对坐标值的事件
        if (buf.type == EV_ABS)
        {
            if (buf.code == ABS_X)
            {
                x = buf.value * 800 / 1024;
                printf("x=%d value=%d\n", x, buf.value);
            }

            if (buf.code == ABS_Y)
            {
                y = buf.value * 480 / 600;
                printf("y=%d value=%d\n", y, buf.value);
            }
        }

        // 模拟按键的事件，就能够知道触摸屏的按压状态
        if ((buf.type == EV_KEY) && (buf.code == BTN_TOUCH) && (buf.value == 0))
        {
            // 密码1
            if ((x >= 270 && x <= 340) && (y >= 115 && y <= 185))
            {
                printf("1\n");

                pass_cur[pass_cnt] = '1';

                if (pass_cnt < (ARRAY_SIZE(pass_cur) - 1))
                    pass_cnt++;

                printf("密码输入:");

                for (i = 0; i < ARRAY_SIZE(pass_cur); i++)
                {
                    printf("%c", pass_cur[i]);
                }

                printf("\n");
            }

            // 密码2
            if ((x >= 365 && x <= 435) && (y >= 115 && y <= 185))
            {
                printf("2\n");
                pass_cur[pass_cnt] = '2';

                if (pass_cnt < (ARRAY_SIZE(pass_cur) - 1))
                    pass_cnt++;

                printf("密码输入:");

                for (i = 0; i < ARRAY_SIZE(pass_cur); i++)
                {
                    printf("%c", pass_cur[i]);
                }

                printf("\n");
            }

            // 密码3
            if ((x >= 460 && x <= 530) && (y >= 115 && y <= 185))
            {
                printf("3\n");

                pass_cur[pass_cnt] = '3';

                if (pass_cnt < (ARRAY_SIZE(pass_cur) - 1))
                    pass_cnt++;

                printf("密码输入:");

                for (i = 0; i < ARRAY_SIZE(pass_cur); i++)
                {
                    printf("%c", pass_cur[i]);
                }

                printf("\n");
            }

            // 密码4
            if ((x >= 270 && x <= 340) && (y >= 265 && y <= 335))
            {
                printf("4\n");

                pass_cur[pass_cnt] = '4';

                if (pass_cnt < (ARRAY_SIZE(pass_cur) - 1))
                    pass_cnt++;

                printf("密码输入:");

                for (i = 0; i < ARRAY_SIZE(pass_cur); i++)
                {
                    printf("%c", pass_cur[i]);
                }

                printf("\n");
            }
            // 密码5
            if ((x >= 365 && x <= 435) && (y >= 265 && y <= 335))
            {
                printf("5\n");

                pass_cur[pass_cnt] = '5';

                if (pass_cnt < (ARRAY_SIZE(pass_cur) - 1))
                    pass_cnt++;

                printf("密码输入:");

                for (i = 0; i < ARRAY_SIZE(pass_cur); i++)
                {
                    printf("%c", pass_cur[i]);
                }

                printf("\n");
            }

            // 密码6
            if ((x >= 460 && x <= 530) && (y >= 265 && y <= 335))
            {
                printf("6\n");

                pass_cur[pass_cnt] = '6';

                if (pass_cnt < (ARRAY_SIZE(pass_cur) - 1))
                    pass_cnt++;

                printf("密码输入:");

                for (i = 0; i < ARRAY_SIZE(pass_cur); i++)
                {
                    printf("%c", pass_cur[i]);
                }

                printf("\n");
            }

            // 密码7
            if ((x >= 270 && x <= 340) && (y >= 285 && y <= 355))
            {
                printf("7\n");

                pass_cur[pass_cnt] = '7';

                if (pass_cnt < (ARRAY_SIZE(pass_cur) - 1))
                    pass_cnt++;

                printf("密码输入:");

                for (i = 0; i < ARRAY_SIZE(pass_cur); i++)
                {
                    printf("%c", pass_cur[i]);
                }

                printf("\n");
            }

            // 密码8
            if ((x >= 365 && x <= 435) && (y >= 285 && y <= 355))
            {
                printf("8\n");

                pass_cur[pass_cnt] = '8';

                if (pass_cnt < (ARRAY_SIZE(pass_cur) - 1))
                    pass_cnt++;

                printf("密码输入:");

                for (i = 0; i < ARRAY_SIZE(pass_cur); i++)
                {
                    printf("%c", pass_cur[i]);
                }

                printf("\n");
            }

            // 密码9
            if ((x >= 460 && x <= 530) && (y >= 285 && y <= 355))
            {
                printf("9\n");

                pass_cur[pass_cnt] = '9';

                if (pass_cnt < (ARRAY_SIZE(pass_cur) - 1))
                    pass_cnt++;

                printf("密码输入:");

                for (i = 0; i < ARRAY_SIZE(pass_cur); i++)
                {
                    printf("%c", pass_cur[i]);
                }

                printf("\n");
            }

            // 密码0
            if ((x >= 365 && x <= 435) && (y >= 365 && y <= 445))
            {
                printf("0\n");

                pass_cur[pass_cnt] = '0';

                if (pass_cnt < (ARRAY_SIZE(pass_cur) - 1))
                    pass_cnt++;

                printf("密码输入:");

                for (i = 0; i < ARRAY_SIZE(pass_cur); i++)
                {
                    printf("%c", pass_cur[i]);
                }

                printf("\n");
            }

            // 确定
            if ((x >= 460 && x <= 530) && (y >= 365 && y <= 445))
            {
                printf("enter\n");

                if (memcmp(pass_cur, pass_buf, 6) == 0)
                {
                    printf("password suceess\n");
                    break;
                }
                else
                {
                    printf("password error\n");
                }

                pass_cnt = 0;
                memset(pass_cur, 0, sizeof(pass_cur));
            }
            // 取消
            if ((x >= 270 && x <= 340) && (y >= 365 && y <= 445))
            {
                printf("del\n");
                pass_cnt = 0;
                memset(pass_cur, 0, sizeof(pass_cur));
            }
        }
    }
    return 0;
}

int icon_app1_func(void);
int icon_app2_func(void);
int icon_app3_func(void);
int icon_app4_func(void);
int icon_app5_func(void);

// 主界面功能
int menu_main_func(void)
{
    int x, y;
    int x_press, y_press;
    int sta_press = 0;
    int icon_pos = 0;
    int rt;
    // 打开触摸屏设备
    int fd_ts = open("/dev/input/event0", O_RDONLY);
    menu_t menu_icon_tbl[] =
        {

            {.name = "主界面", .fun = NULL, .parent = NULL, .child = NULL},
            {.name = "游戏", .fun = icon_app1_func, .parent = &menu_main, .child = NULL},
            {.name = "相册", .fun = icon_app2_func, .parent = &menu_main, .child = NULL},
            {.name = "绘画", .fun = icon_app3_func, .parent = &menu_main, .child = NULL},
            {.name = "音乐", .fun = icon_app4_func, .parent = &menu_main, .child = NULL},
            {.name = "视频", .fun = icon_app5_func, .parent = &menu_main, .child = NULL},
        };
    // 主界面
    lcd_draw_bmp(0, 0, "pic/d2.bmp", 0);

    // 选择字体
    lcd_font_select("/usr/share/fonts/simkai.ttf");

    // 绘制字体
    int draw_result_one = lcd_draw_string("游戏", 260, 455, 0xFFFFFF, 20);
    int draw_result_two = lcd_draw_string("相册", 380, 455, 0xFFFFFF, 20);
    int draw_result_three = lcd_draw_string("绘图", 500, 455, 0xFFFFFF, 20);
    int draw_result_four = lcd_draw_string("音乐", 380, 455, 0xFFFFFF, 20);
    int draw_result_five = lcd_draw_string("视频", 500, 455, 0xFFFFFF, 20);
    
    if (draw_result_one == -1)
    {
        printf("Error drawing string.\n");
    }

    // 添加调试输出语句
    printf("After drawing string.\n");

    while (1)
    {
        read(fd_ts, &buf, sizeof(buf));

        // 绝对坐标值的事件
        if (buf.type == EV_ABS)
        {
            if (buf.code == ABS_X)
            {
                x = buf.value * 800 / 1024;
                printf("x=%d value=%d\n", x, buf.value);
            }

            if (buf.code == ABS_Y)
            {
                y = buf.value * 480 / 600;
                printf("y=%d value=%d\n", y, buf.value);
            }
        }

        // 模拟按键的事件，就能够知道触摸屏的按压状态
        if ((buf.type == EV_KEY) && (buf.code == BTN_TOUCH) && (buf.value == 0))
        {

            if (x > 720 && x < LCD_WIDTH && y >= 400 && y < LCD_HEIGHT)
            {
                // 返回锁屏
                return 1;
            }
            if (y >= 385 && y <= 470 && icon_pos == 0)
            {
                if (x > 240 && x <= 320)
                {
                    icon_pos = 1;
                }
                else if (x > 350 && x <= 450)
                {
                    icon_pos = 2;
                }
                else if (x > 470 && x <= 560)
                {
                    icon_pos = 3;
                }
                 else if (x > 470 && x <= 560)
                {
                    icon_pos = 4;
                }
                 else if (x > 570 && x <= 700)
                {
                    icon_pos = 5;
                }

                else
                {
                    continue;
                }
                printf("运行s\n", menu_icon_tbl[icon_pos].name);
                if (menu_icon_tbl[icon_pos].fun)
                {
                    menu_icon_tbl[icon_pos].fun();
                }
                /*有程序退出，则重置icon_pos，并显示主桌面图片*/
                icon_pos = 0;
            }
        }
    }
    close(fd_ts);
    return 0;
}

// 应用
int icon_app1_func(void)
{
    printf("icon_app1_func\n");
    playGoGame();

    return 1;
}

int icon_app2_func(void)
{
    const char *bmp_photo_tbl[] = {
        "pic/photo/1.bmp",
        "pic/photo/2.bmp",
        "pic/photo/3.bmp",
        "pic/photo/4.bmp",
        "pic/photo/5.bmp",
    };
    printf("icon_app2_func\n");
    int i = 0;
    int ts_x_press, ts_y_press;
    int ts_x, ts_y, ts_sta;
    int rt;
    int pic01, pic02, pic03, pic04;
    lcd_draw_bmp(0, 0, "pic/photo/5.bmp", 0);
    for (int num = 0; num < 4;)
    {
        pic01 = num;
        lcd_draw_bmp_scale(30, 20, bmp_photo_tbl[num++]);
        pic02 = num;
        lcd_draw_bmp_scale(420, 20, bmp_photo_tbl[num++]);
        pic03 = num;
        lcd_draw_bmp_scale(30, 260, bmp_photo_tbl[num++]);
        pic04 = num;
        lcd_draw_bmp_scale(420, 260, bmp_photo_tbl[num++]);
    }
    bool is_pre = true;

    while (1)
    {
        rt = ts_read(&ts_x, &ts_y, &ts_sta);
        if (rt < 0)
            continue;

        printf("ts_x:%d ts_y:%d ts_sta:%d\n", ts_x, ts_y, ts_sta);
        // static int isSliding = 0; // 标志变量，表示是否正在滑动

        // 保存点击后的坐标
        if (ts_sta)
        {
            ts_x_press = ts_x;
            ts_y_press = ts_y;
            // isSliding = 0; // 点击时，设置为非滑动状态

            // 判断点击区域
            if (is_pre)
            { // 只有在非滑动状态下才处理点击

                if (ts_x >= 30 && ts_x <= 380 && ts_y >= 20 && ts_y <= 220)
                {
                    ts_x = -1;
                    ts_y = -1;
                    lcd_draw_bmp(0, 0, bmp_photo_tbl[pic01], 0);
                    printf("点击了第一个小图区域\n");
                    is_pre = false;
                }
                else if (ts_x >= 420 && ts_x <= 770 && ts_y >= 20 && ts_y <= 220)
                {
                    ts_x = -1;
                    ts_y = -1;
                    lcd_draw_bmp(0, 0, bmp_photo_tbl[pic02], 0);
                    printf("点击了第二个小图区域\n");
                    is_pre = false;
                }
                else if (ts_x >= 30 && ts_x <= 380 && ts_y >= 260 && ts_y <= 460)
                {
                    ts_x = -1;
                    ts_y = -1;
                    lcd_draw_bmp(0, 0, bmp_photo_tbl[pic03], 0);
                    printf("点击了第三个小图区域\n");
                    is_pre = false;
                }
                else if (ts_x >= 420 && ts_x <= 770 && ts_y >= 260 && ts_y <= 460)
                {
                    ts_x = -1;
                    ts_y = -1;
                    lcd_draw_bmp(0, 0, bmp_photo_tbl[pic04], 0);
                    printf("点击了第四个小图区域\n");
                    is_pre = false;
                }
            }
            continue;
        }
        else if (!is_pre) // ts_sta == 0, 触摸已释放
        {
            // 左滑切换上一张图片
            if ((ts_x - ts_x_press) < -100)
            {
                if (i > 0) // 确保不会越界
                {
                    ts_x = -1;
                    ts_y = -1;
                    i--;
                    lcd_draw_bmp(0, 0, bmp_photo_tbl[i], 0);
                }
                printf("向左滑动\n");
                continue;
                // isSliding = 1; // 设置为滑动状态
            }

            // 右滑切换下一张图片
            if ((ts_x - ts_x_press) > 100)
            {
                if (i < ((ARRAY_SIZE(bmp_photo_tbl) - 1)))
                {
                    ts_x = -1;
                    ts_y = -1;
                    i++;
                    lcd_draw_bmp(0, 0, bmp_photo_tbl[i], 0);
                }
                printf("向右滑动\n");
                continue;
                // isSliding = 1; // 设置为滑动状态
            }

            // 向上滑动
            if (ts_y - ts_y_press < -100)
            {
                ts_x = -1;
                ts_y = -1;
                printf("向上滑动\n");

                return icon_app2_func();
            }

            // 向下滑动退出，需在滑动状态下
            if (ts_y - ts_y_press > 100)
            {
                ts_x = -1;
                ts_y = -1;
                printf("向下滑动\n");
                return menu_main_func();
            }
        }
    }

    return menu_main_func();
}

int icon_app3_func(void)
{

    printf("icon_app3_func\n");               // 打印函数名，用于调试
    lcd_draw_bmp(0, 0, "pic/art/art.bmp", 0); // 在LCD上绘制位图
    // 打开触摸屏设备
    int fd_ts = open("/dev/input/event0", O_RDONLY);
    // 颜色选取区域初始化为红色
    // lcd_fill(0, 0, 80, 80, RGB(255, 0, 0));

    struct input_event ie;  // 定义输入事件结构体
    int ts_x, ts_y, ts_sta; // 触摸屏坐标和状态
    int rt;                 // 读取触摸屏事件的返回值
    unsigned int pen_color; // 画笔颜色初始化

    while (1) // 无限循环，直到用户退出
    {
        rt = read(fd_ts, &ie, sizeof(ie)); // 读取触摸屏事件

        if (rt < 0) // 如果读取失败，则继续循环
            continue;

        // 处理绝对坐标事件
        if (ie.type == EV_ABS)
        {
            if (ie.code == ABS_X)
                ts_x = ie.value * 800 / 1024; // 将触摸屏的绝对X坐标转换为屏幕坐标
            if (ie.code == ABS_Y)
                ts_y = ie.value * 480 / 600; // 将触摸屏的绝对Y坐标转换为屏幕坐标
        }

        // 处理按键事件
        if (ie.type == EV_KEY && ie.code == BTN_TOUCH)
        {
            ts_sta = ie.value; // 获取触摸屏的状态

            // 触摸屏点击后的释放状态
            if (ts_sta == 0)
            {
                // 检查是否点击了特定区域以执行操作
                if (ts_y > 0 && ts_y <= 60)
                {
                    if (ts_x >= 740)
                    {
                        // 退出绘画模式
                        return menu_main_func();
                    }
                    if (ts_x >= 660 && ts_x < 720)
                    {
                        // 切换擦除
                        pen_color = RGB(255, 255, 255);
                    }
                    if (ts_x > 0 && ts_x <= 65)
                    {
                        // 切换画笔颜色为红色
                        pen_color = RGB(255, 0, 0);
                    }
                    if (ts_x > 80 && ts_x <= 150)
                    {
                        // 切换画笔颜色为蓝色
                        pen_color = RGB(0, 0, 255);
                    }
                    continue;
                }
            }
        }

        // 处理绘制事件
        if (ts_y > 70 && ts_sta)
        { // 在触摸点绘制当前画笔颜色的点
            lcd_fill(ts_x, ts_y, 15, 15, pen_color);
        }
    }
    return 1; // 函数返回1，表示成功执行
}

int icon_app4_func(void)
{
    printf("icon_app4_func\n");
    return 1;

}

int icon_app5_func(void)
{
    printf("icon_app5_func\n");
   video_play();
   return 1; 
}

menu_t menu_startup = {
    .name = "开机界面",
    .fun = menu_startup_func,
    .parent = NULL,
    .child = &menu_pass,
};

menu_t menu_pass = {
    .name = "锁屏界面",
    .fun = menu_pass_func,
    .parent = &menu_startup,
    .child = &menu_login,
};

menu_t menu_login = {
    .name = "登陆界面",
    .fun = menu_login_func,
    .parent = &menu_pass,
    .child = &menu_main,
};

menu_t menu_main = {
    .name = "主界面",
    .fun = menu_main_func,
    .parent = &menu_login,
    .child = NULL,
};

int main()
{

    menu_t *pmenu = &menu_startup;
    // 打开 LCD 设备
    lcd_open();

    while (1)
    {
        if (pmenu->fun)
        {
            printf("执行%s\n", pmenu->name);
            // 如果函数运行完毕，返回值为1,进入父菜单
            if (pmenu->fun())
            {
                pmenu = pmenu->parent;
                continue;
            }
        }
        if (pmenu->child == NULL)
        {
            printf("没有子菜单\n");
            printf("进入主界面\n");
            pmenu = &menu_main;
            continue;
        }
        // 得到子菜单
        pmenu = pmenu->child;
    }

    // 关闭 LCD 设备
    lcd_close();
    return 0;
}