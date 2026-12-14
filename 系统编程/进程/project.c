#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <linux/input.h>
#include <sys/mman.h>
#include <stdbool.h>
#include "font.h"

#define MPLAYER_PATH "/tmp/fifo"


static int  fifo_flag;
static int  mplayer_flag;
static char mplayer_cmd[256];
static int fifo_fd;
static char movie_cmd_buf[256] = {0};
static char mp4_buf[256] = {0};
static int *g_pfb;
static int g_fd_lcd;
struct input_event buf;

int movie_flag = 1;
int madplay_flag = 0;

int lcd_draw_bmp();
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

// 界面结构体
typedef struct _menu_t
{
    const char *name;       // 菜单名字
    int (*fun)(void);       // 菜单执行功能函数
    struct _menu_t *parent; // 父菜单
    struct _menu_t *child;  // 子菜单

} menu_t;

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

// 0、打开管道文件，让命令得以从此管道输入 
int MPLAYER_OpenFifo(void)
{
    if(fifo_flag == 0)
    {
        //0.判断文件是否存在
        //存在   -->  0  --> 假  -->if的内容不执行
        //不存在 --> -1  --> 真  -->if的内容执行
        if(access(MPLAYER_PATH,F_OK) == -1)  
        {
            //1.创建管道文件c
            int ret = mkfifo(MPLAYER_PATH,0777);
            if(ret == -1)
            {
                printf("mkfifo error!\n");
                return -1;
            }	
        }

        //2.访问管道文件
        fifo_fd = open(MPLAYER_PATH,O_RDWR);
        if(fifo_fd < 0)
        {
            printf("open fifo error!\n");
            return -2;
        }

        fifo_flag = 1;
    }

	return 0;
}

// 1、关闭管道
void MPLAYER_CloseFifo(void)
{
    fifo_flag = 0;
	close(fifo_fd);
}

// 2、播放音视频
void MPLAYER_Play(int x, int y, int w, int h, char * mplayer_path)
{
	if(mplayer_flag == 0)	// 只让其执行一次
	{
		bzero(mplayer_cmd, sizeof(mplayer_cmd)); //清0
		sprintf(mplayer_cmd, "mplayer -slave -quiet -input file=%s -geometry %d:%d -zoom -x %d -y %d %s &", 
			MPLAYER_PATH, x, y, w, h, mplayer_path);
		system(mplayer_cmd);
		mplayer_flag = 1;
	}
}

// 3、音视频音量
void MPLAYER_AdjustVolume(int movie_volume_num)
{
	bzero(mplayer_cmd, sizeof(mplayer_cmd));
	sprintf(mplayer_cmd, "volume %d\n", movie_volume_num);	// -12到12
	write(fifo_fd,mplayer_cmd,strlen(mplayer_cmd));
}

// 4、音视频快进、快退
void MPLAYER_ForwardBehind(int movie_fw_bh_num)
{
	bzero(mplayer_cmd, sizeof(mplayer_cmd));
	sprintf(mplayer_cmd, "seek %d\n", movie_fw_bh_num);	  // 比如：负整数就是后退， 正整数快进
	write(fifo_fd,mplayer_cmd,strlen(mplayer_cmd));
}


// 5、音视频暂停/继续
void MPLAYER_Stop(void)
{
	bzero(mplayer_cmd, sizeof(mplayer_cmd));
	strcpy(mplayer_cmd, "pause\n");
	write(fifo_fd,mplayer_cmd,strlen(mplayer_cmd));

}

// 6、音视频退出
void MPLAYER_Quit()
{
	bzero(mplayer_cmd, sizeof(mplayer_cmd));
	strcpy(mplayer_cmd, "quit 0\n");
	write(fifo_fd,mplayer_cmd,strlen(mplayer_cmd));
	mplayer_flag = 0;
}

// 7、视频静音设置1为静音开启，0为关闭
void MPLAYER_Mute(int mute_num)
{
	bzero(mplayer_cmd, sizeof(mplayer_cmd));
	sprintf(mplayer_cmd, "mute %d\n", mute_num);
	write(fifo_fd,mplayer_cmd,strlen(mplayer_cmd));
}


// 视频播放
int video_play(void)
{
    printf("进入视频播放器\n");
    // 1、打开视频控制管道文件
    MPLAYER_OpenFifo();

    // 2、
    int i = 0;
    int ts_x_press, ts_y_press;
    int ts_x, ts_y, ts_sta;
    int rt;
    bool is_pre = true;
    int a = 0;
    lcd_draw_bmp(0, 0, "pic/video/1.bmp");
    MPLAYER_Play(0, 40, 800, 350, "1.mp4");
    while (1)
    {
        rt = ts_read(&ts_x, &ts_y, &ts_sta);
        if (rt < 0)
            continue;

        printf("ts_x:%d ts_y:%d ts_sta:%d\n", ts_x, ts_y, ts_sta);

        // 保存点击后的坐标
        if (ts_sta)
        {
            ts_x_press = ts_x;
            ts_y_press = ts_y;

            // 判断点击区域
            if (is_pre)
            { // 只有在非滑动状态下才处理点击
              if (ts_x >= 30 && ts_x <= 70 && ts_y >= 410 && ts_y <= 450)
                {
                    ts_x = -1;
                    ts_y = -1;
                    MPLAYER_Stop();
                    printf("点击了播放/暂停\n");
                }
               
                else if (ts_x >= 0 && ts_x <= 400 && ts_y >= 50 && ts_y <= 380)
                {
                    ts_x = -1;
                    ts_y = -1;
                    a = -1+a;
                    MPLAYER_ForwardBehind(a);
                    printf("点击了回退\n");
                }
                else if (ts_x >= 400 && ts_x <= 800 && ts_y >= 50 && ts_y <= 380)
                {
                    ts_x = -1;
                    ts_y = -1;
                    a = 1+a;
                    MPLAYER_ForwardBehind(a);
                    printf("点击了快近\n");
                }

                else if (ts_x >= 760 && ts_x <= 800 && ts_y >= 0 && ts_y <= 40)
                {
                    MPLAYER_Quit();
                    // 关闭视频控制管道文件
                    MPLAYER_CloseFifo();
                    lcd_draw_bmp(0, 0, "pic/video/1.bmp");
                    return menu_main_func();
                }
                else if (ts_x >= 0 && ts_x <= 40 && ts_y >= 0 && ts_y <= 40)
                {
                    MPLAYER_Quit();
                    // 关闭视频控制管道文件
                    MPLAYER_CloseFifo();
                    lcd_draw_bmp(0, 0, "pic/video/1.bmp");
                    return menu_main_func();
                }
            }
            continue;
        }
        else if (!is_pre) // ts_sta == 0, 触摸已释放
        {
            // 左滑减音量
            if ((ts_x - ts_x_press) < -100)
            {
                if (ts_x >= 700 && ts_x <= 770 && ts_y >= 410 && ts_y <= 450) // 确保不会越界
                {
                    ts_x = -1;
                    ts_y = -1;
                    a = -2+a;
                    MPLAYER_AdjustVolume(a);
                }
                printf("音量减\n");
                continue;
            }

            // 右滑加音量
            if ((ts_x - ts_x_press) > 100)
            {
                if (ts_x >= 700 && ts_x <= 770 && ts_y >= 410 && ts_y <= 450)
                {
                    ts_x = -1;
                    ts_y = -1;
                    a = 2+a;
                    MPLAYER_AdjustVolume(a);
                }
                printf("音量加\n");
                continue;
            }
        }
    }

    // 3、打关闭视频控制管道文件
    MPLAYER_CloseFifo();
}

// 音乐播放
int music_play(void)
{
    printf("进入音乐播放器\n");
    lcd_draw_bmp(0, 0, "pic/music/1.bmp");
    
    int i = 0;
    int ts_x_press, ts_y_press;
    int ts_x, ts_y, ts_sta;
    int rt;
    bool is_pre = true;
    int a = 0;
    while (1)
    {
        rt = ts_read(&ts_x, &ts_y, &ts_sta);
        if (rt < 0)
            continue;

        printf("ts_x:%d ts_y:%d ts_sta:%d\n", ts_x, ts_y, ts_sta);

        // 保存点击后的坐标
        if (ts_sta)
        {
            ts_x_press = ts_x;
            ts_y_press = ts_y;

            // 判断点击区域
            if (is_pre)
            { // 只有在非滑动状态下才处理点击
              if (ts_x >= 355&& ts_x <= 445&& ts_y >= 380 && ts_y <= 480)
                {
                    ts_x = -1;
                    ts_y = -1;
                    MPLAYER_Play(0,0,0,0,"1.mp3");
                    printf("点击了播放\n");
                }
                if (ts_x >= 265&& ts_x <= 350&& ts_y >= 380 && ts_y <= 480)
                {
                    ts_x = -1;
                    ts_y = -1;
                    MPLAYER_Stop();
                    printf("点击了暂停\n");
                }
                else if (ts_x >= 170 && ts_x <= 260 && ts_y >= 380 && ts_y <= 480)
                {
                    ts_x = -1;
                    ts_y = -1;
                    MPLAYER_Stop();
                    printf("点击了播放\n");
                }
                else if (ts_x >=445 && ts_x <= 535&&ts_y >= 380 && ts_y <= 480)
                {
                    ts_x = -1;
                    ts_y = -1;
                    a = -1;
                    
                    printf("点击了上一首\n");
                }
                else if (ts_x >= 540 && ts_x <= 630 && ts_y >= 380 && ts_y <= 480)
                {
                    ts_x = -1;
                    ts_y = -1;
                    a = 1;
                    
                    printf("点击了下一首\n");
                }

                else if (ts_x >= 760 && ts_x <= 800 && ts_y >= 0 && ts_y <= 40)
                {
                    MPLAYER_Quit();
                    MPLAYER_CloseFifo();
                    lcd_draw_bmp(0, 0, "pic/video/1.bmp");
                    return menu_main_func();
                   
                }
                else if (ts_x >= 0 && ts_x <= 40 && ts_y >= 0 && ts_y <= 40)
                {
                    MPLAYER_Quit();
                    MPLAYER_CloseFifo();
                    lcd_draw_bmp(0, 0, "pic/video/1.bmp");
                    return menu_main_func();
                }
            }
            continue;
        }
        else if (!is_pre) // ts_sta == 0, 触摸已释放
        {
            // 左滑减音量
            if ((ts_x - ts_x_press) < -100)
            {
                if (ts_x >= 700 && ts_x <= 770 && ts_y >= 410 && ts_y <= 450) // 确保不会越界
                {
                    ts_x = -1;
                    ts_y = -1;
                    a=-1+a;
                   MPLAYER_AdjustVolume(a);
                }
                printf("音量减\n");
                continue;
            }

            // 右滑加音量
            if ((ts_x - ts_x_press) > 100)
            {
                if (ts_x >= 700 && ts_x <= 770 && ts_y >= 410 && ts_y <= 450)
                {
                    ts_x = -1;
                    ts_y = -1;
                    a = 2;
                    MPLAYER_AdjustVolume(a);
                }
                printf("音量加\n");
                continue;
            }
        }
    }
}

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
int lcd_draw_bmp(int x, int y, const char *path_name)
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
    // printf("位图文件大小:%d\n", file_head.bfSize);
    // 读取位图信息头
    BITMAPINFOHEADER info_head;
    read(fd_bmp, &info_head, sizeof(info_head));
    // 打印位图尺寸和色深
    // printf("位图的尺寸[%d x %d]\n", info_head.biWidth, info_head.biHeight);
    // printf("位图的色深%d\n", info_head.biBitCount);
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
    // printf("成功读取到RGB数据，总共读取到%d字节\n", bmp_rgb_size);
    // 关闭位图文件
    close(fd_bmp);
    int x_pos, y_pos;
    int color;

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

    return 0;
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
    // printf("[lcd_draw_string] len = %d\n", len);
    // printf("[lcd_draw_string] cn_total = %d, en_total=%d\n", cn_total, en_total);

    // printf("数量加载成功\n");

    // 字体大小的设置
    fontSetSize(g_font, font_size);

    unsigned int bitmap_draw_board_width = cn_total * font_size + en_total * font_size / 2;
    unsigned int bitmap_draw_board_height = font_size;

    // printf("[lcd_draw_string] bitmap_draw_board_width=%d\n", bitmap_draw_board_width);
    // printf("[lcd_draw_string] bitmap_draw_board_height=%d\n", bitmap_draw_board_height);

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
    // printf("字体显示\n");

    // 销毁画板
    destroyBitmap(bm);
    // printf("画板销毁\n");

    return 0;
}

int icon_video_func(void);
int icon_music_func(void);
int menu_main_func(void);

menu_t menu_main = {
    .name = "主界面",
    .fun = menu_main_func,
    .parent = NULL,
    .child = NULL,
};


// 音乐播放器功能
int icon_music_func(void)
{
 music_play();
 return 0;
}         

// 视频播放器功能
int icon_video_func(void)
{
    video_play();
    return 0;
}


// 主界面功能函数
int menu_main_func(void)
{
    int touch_x, touch_y;
    int icon_position = 0;
    int touch_status = 0;

    // 打开触摸屏设备
    int fd_ts = open("/dev/input/event0", O_RDONLY);
    if (fd_ts < 0)
    {
        printf("Failed to open touchscreen device.\n");
        return -1;
    }

    menu_t menu_icons[] =
        {
            {"主界面", NULL, NULL, NULL},
            {"音乐播放器", icon_music_func, NULL, NULL},
            {"视频播放器", icon_video_func, NULL, NULL}};

    // 绘制主界面背景
    lcd_draw_bmp(0, 0, "/tmp/pic/1.bmp");

    // 选择字体
    lcd_font_select("/usr/share/fonts/simkai.ttf");

    // 绘制字体
    lcd_draw_string("音乐播放器", 210, 340, 0xFFFFFF, 36);
    lcd_draw_string("视频播放器", 490, 340, 0xFFFFFF, 36);

    printf("进入主界面\n");

    while (1)
    {
        read(fd_ts, &buf, sizeof(buf));

        // 绝对坐标值的事件
        if (buf.type == EV_ABS)
        {
            if (buf.code == ABS_X)
            {
                touch_x = buf.value * 800 / 1024;
                printf("x=%d value=%d\n", touch_x, buf.value);
            }

            if (buf.code == ABS_Y)
            {
                touch_y = buf.value * 480 / 600;
                printf("y=%d value=%d\n", touch_y, buf.value);
            }
        }

        // 模拟按键的事件，就能够知道触摸屏的按压状态
        if ((buf.type == EV_KEY) && (buf.code == BTN_TOUCH) && (buf.value == 0))
        {
            printf("Touch event detected!\n");
            // if (touch_x > 720 && touch_x < 800 && touch_y >= 400 && touch_y < 480)
            // {
            //     // 返回锁屏
            //     close(fd_ts);
            //     return 1;
            //}
            if (touch_y >= 140 && touch_y <= 320 && icon_position == 0)
            {
                if (touch_x > 210 && touch_x <= 390)
                {
                    icon_position = 1;
                }
                else if (touch_x > 480 && touch_x <= 660)
                {
                    icon_position = 2;
                }
                else
                {
                    continue;
                }
                printf("运行%s\n", menu_icons[icon_position].name);
                if (menu_icons[icon_position].fun)
                {
                    menu_icons[icon_position].fun();
                }
                // 重置图标位置
                icon_position = 0;
            }
        }
    }

    close(fd_ts);
    printf("关闭触摸板\n");
    return 0;
}

// 主函数
int main(int argc, char const *argv[])
{
    menu_t *pmenu = &menu_main;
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
