/* 密码登录功能，密码共6位，且需匹配开发板的pass.txt存储的密码，若匹配成功 */
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>

#include <sys/mman.h> //mmap
#include <string.h>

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

char color_buf[800 * 480 * 4] = {0};

unsigned int *g_fb = NULL;

int g_fd_lcd;

// 描点操作
void lcd_draw_point(int x, int y, unsigned int color)
{

    *(g_fb + y * 800 + x) = color;
}

// 清屏操作
void lcd_clear(unsigned int color)
{

    int x, y;

    for (y = 479; y >= 0; y--)
    {
        for (x = 0; x < 800; x++)
        {
            // 对每个像素点进行赋值
            lcd_draw_point(x, y, color);
        }
    }
}

// 位图显示
int lcd_draw_bmp(const char *pathname, int x, int y)
{

    // 打开4.bmp
    int fd_bmp = open(pathname, O_RDONLY);

    if (fd_bmp < 0)
    {
        printf("open %s fail\n", pathname);
        return -1;
    }

    // 位图文件头
    BITMAPFILEHEADER file_head;
    read(fd_bmp, &file_head, sizeof(file_head));
    printf("%s图片大小:%d bytes\n", pathname, file_head.bfSize);

    // 位图信息段，获取位图的高度、宽度、颜色深度
    BITMAPINFOHEADER info_head;
    read(fd_bmp, &info_head, sizeof(info_head));
    printf("%s图片尺寸:宽%d 高%d\n", pathname, info_head.biWidth, info_head.biHeight);
    printf("%s图片颜色深度:%d\n", pathname, info_head.biBitCount);

    int bmp_rgb_size = info_head.biWidth * info_head.biHeight * info_head.biBitCount / 8;

    // 定义一个变长数组
    char bmp_buf[bmp_rgb_size];

    // 读取该bmp的所有RGB的数据
    read(fd_bmp, bmp_buf, bmp_rgb_size);

    // 关闭bmp文件
    close(fd_bmp);

    // 开始显示图片
    int x_s = x;
    int y_s = y;
    int x_e = x_s + info_head.biWidth;
    int y_e = y_s + info_head.biHeight;

    int x_pos, y_pos;

    unsigned int color;
    int i = 0;

    for (y_pos = y_e - 1; y_pos >= y_s; y_pos--)
    {
        for (x_pos = x_s; x_pos < x_e; x_pos++, i += 3)
        {

            color = (bmp_buf[i + 2] << 16) | (bmp_buf[i + 1] << 8) | bmp_buf[i];
            lcd_draw_point(x_pos, y_pos, color);
        }
    }

    return 0;
}

void lcd_num(int num)
{
    switch (num)
    {
    case 1:
        lcd_draw_bmp( "pass1.bmp",0, 0);
        break;
    case 2:
        lcd_draw_bmp("pass2.bmp",0, 0);
        break;
    case 3:
        lcd_draw_bmp( "pass3.bmp",0, 0);
        break;
    case 4:
        lcd_draw_bmp("pass4.bmp",0, 0);
        break;
    case 5:
        lcd_draw_bmp("pass5.bmp",0, 0);
        break;
    case 6:
        lcd_draw_bmp( "pass6.bmp",0, 0);
        break;
    default:
        printf("Invalid number. Please enter a number between 1 and 6.\n");
    }
}

int lcd_open(const char *pathname)
{
    // 打开/dev/fb0
    int g_fd_lcd = open(pathname, O_RDWR);

    if (g_fd_lcd < 0)
    {
        printf("open %s fail\n", pathname);
        return -1;
    }

    // 将设备文件/dev/fb0映射到内存
    g_fb = mmap(NULL,                   // 映射区的起始地址由系统自动分配
                800 * 480 * 4,          // 映射内存的大小，往往填写文件的大小
                PROT_READ | PROT_WRITE, // 映射区的保护形式，当前是可读可写
                MAP_SHARED,             // 共享，把映射内存的数据同步到文件
                g_fd_lcd,               // 映射的文件描述符
                0);                     // 文件的偏移量，0就不需要进行的偏移

    if (g_fb == MAP_FAILED)
    {
        printf("mmap fail\n");
        return -1;
    }

    return 0;
}

int lcd_close(void)
{
    if (g_fd_lcd > 0)
        close(g_fd_lcd);

    // 解除内存映射
    if (g_fb)
        munmap(g_fb, 800 * 480 * 4);

    return 0;
}

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

int main(int argc, char **argv)
{
    struct input_event buf;

    int x, y;
    int x_press, y_press;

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

    // 显示密码登录图片
    lcd_draw_bmp("sp.bmp", 0, 0);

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

                printf("pass cur:");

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

                printf("pass cur:");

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

                printf("pass cur:");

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

                printf("pass cur:");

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

                printf("pass cur:");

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

                printf("pass cur:");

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

                printf("pass cur:");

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

                printf("pass cur:");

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

                printf("pass cur:");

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

                printf("pass cur:");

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

    // 关闭触摸屏的设备
    close(fd_ts);

    // 关闭LCD的设备
    lcd_close();

    // 返回0是正确，没有错误，也就是的正确的返回
    return 0;
}