#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/mman.h>
#include <stdlib.h>
#include "jpeglib.h"

static int *g_pfb;
static int g_fd_lcd;

int lcd_open(void)
{
    // 以可读可写的方式，打开LCD设备
    g_fd_lcd = open("/dev/fb0", O_RDWR);
    if (g_fd_lcd < 0)
    {
        printf("open lcd fail\n");
        return -1;
    }
    g_pfb = mmap(NULL,                   // 映射区的起始地址是由系统自动分配
                 800 * 480 * 4,          // 需要映射区的大小(填写文件大小)
                 PROT_READ | PROT_WRITE, // 映射区的保护形式既可读又可写
                 MAP_SHARED,             // 共享，把对内存的访问复制到文件
                 g_fd_lcd,               // 需要映射的文件描述符
                 0);                     // 文件的偏移量 0 就是不需要偏移;如果需要偏移，是内存大小的倍数
    if (g_pfb == MAP_FAILED)
    {
        printf("mmap fail\n");
        return -1;
    }
    return 0;
}
void lcd_close(void)
{
    // 解除内存映射
    if (g_pfb)
        munmap(g_pfb, 800 * 480 * 4);
    // 关闭lcd设备
    if (g_fd_lcd > 0)
        close(g_fd_lcd);
}
void lcd_draw_point(int x, int y, unsigned int color)
{
    *(g_pfb + y * 800 + x) = color;
}
int lcd_draw_jpg(unsigned int x, unsigned int y, const char *pjpg_path)
{
    /*定义解码对象，错误处理对象*/
    struct jpeg_decompress_struct cinfo;
    struct jpeg_error_mgr jerr;
    unsigned int i = 0;
    unsigned int color = 0;
    unsigned int x_s = x;
    unsigned int x_e;
    unsigned int y_e;
    FILE *pjpg_file;
    int jpg_fd;
    unsigned int jpg_size;
    unsigned int jpg_width;
    unsigned int jpg_height;
    if ((pjpg_file = fopen(pjpg_path, "r")) == NULL)
    {
        printf("can't open %s\n", pjpg_path);
        return -1;
    }
    /*注册出错处理*/
    cinfo.err = jpeg_std_error(&jerr);
    /*创建解码*/
    jpeg_create_decompress(&cinfo);
    /*指定解码数据来源*/
    jpeg_stdio_src(&cinfo, pjpg_file);
    /*读文件头信息*/
    jpeg_read_header(&cinfo, TRUE);
    /*开始解码*/
    jpeg_start_decompress(&cinfo);
    unsigned char *p = calloc(1, cinfo.output_width * 3);
    unsigned char *pcolor_buf = p;
    /*读解码数据，进行逐行读取*/
    while (cinfo.output_scanline < cinfo.output_height)
    {
        pcolor_buf = p;
        /* 每次读取jpg一行的rgb值 */
        jpeg_read_scanlines(&cinfo, &pcolor_buf, 1);
        for (i = 0; i < cinfo.output_width; i++)
        {
            /* 获取rgb值 */
            color = *(pcolor_buf + 2);
            color = color | *(pcolor_buf + 1) << 8;
            color = color | *(pcolor_buf) << 16;
            /* 显示像素点 */
            lcd_draw_point(x, y, color);
            pcolor_buf += 3;
            x++;
        }
        /* 换行 */
        y++;
        x = x_s;
    }
    /* 解码完成 */
    jpeg_finish_decompress(&cinfo);
    jpeg_destroy_decompress(&cinfo);
    /* 释放指针p指向的堆空间 */
    free(p);
    /* 关闭jpg文件 */
    fclose(pjpg_file);
    return 0;
}
int main(int argc, char **argv)
{
    // 打开LCD设备
    lcd_open();
    // 显示JPG
    lcd_draw_jpg(0, 0, "02.jpg");
    // 关闭LCD设备
    lcd_close();
    // 正确的返回
    return 0;
}