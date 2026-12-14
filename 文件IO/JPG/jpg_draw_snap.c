#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/mman.h>
#include <stdlib.h>
#include <linux/fb.h>
#include "jpeglib.h"
static int *g_fb;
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
    g_fb = mmap(NULL,                   // 映射区的起始地址是由系统自动分配
                800 * 480 * 4,          // 需要映射区的大小(填写文件大小)
                PROT_READ | PROT_WRITE, // 映射区的保护形式既可读又可写
                MAP_SHARED,             // 共享，把对内存的访问复制到文件
                g_fd_lcd,               // 需要映射的文件描述符
                0);                     // 文件的偏移量 0 就是不需要偏移;如果需要偏移，是内存大小的倍数
    if (g_fb == MAP_FAILED)
    {
        printf("mmap fail\n");
        return -1;
    }
    return 0;
}
void lcd_close(void)
{
    // 解除内存映射
    if (g_fb)
        munmap(g_fb, 800 * 480 * 4);
    // 关闭lcd设备
    if (g_fd_lcd > 0)
        close(g_fd_lcd);
}
void lcd_draw_point(int x, int y, unsigned int color)
{
    *(g_fb + y * 800 + x) = color;
}

int lcd_draw_jpg(const char *pathname, int x, int y)
{
    struct jpeg_decompress_struct cinfo;
    struct jpeg_error_mgr jerr;
    FILE *infile;

    if ((infile = fopen(pathname, "rb")) == NULL)
    {
        fprintf(stderr, "can't open %s\n", pathname);
        return 0;
    }
    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_decompress(&cinfo);
    jpeg_stdio_src(&cinfo, infile);
    jpeg_read_header(&cinfo, TRUE);

    // 确保不进行图像缩放
    cinfo.scale_num = 1;
    cinfo.scale_denom = 1;

    jpeg_start_decompress(&cinfo);

    int line_rgb_size = cinfo.output_width * cinfo.output_components;
    printf("jpg 宽度:%d 高度:%d 像素点大小:%d\n",
           cinfo.output_width,
           cinfo.output_height,
           cinfo.output_components);

    // 定义一个变长数组
    unsigned char line_rgb_buf[line_rgb_size];

    unsigned char *p = line_rgb_buf;

    unsigned int color;

    int x_end = x + cinfo.output_width;
    int y_end = y + cinfo.output_height;
    int x_pos, y_pos;

    // 读解码数据，进行逐行读取
    while (cinfo.output_scanline < cinfo.output_height && y_pos < y_end)
    {
        p = line_rgb_buf;

        // 读取一行的 rgb 值
        jpeg_read_scanlines(&cinfo, &p, 1);

        for (x_pos = x; x_pos < x_end && x_pos < 800; x_pos++)
        {
            /*获取 rgb 值*/
            color = (*p++) << 16;
            color |= (*p++) << 8;
            color |= (*p++);

            lcd_draw_point(x_pos, y_pos, color);
        }

        y_pos++;
    }

    jpeg_finish_decompress(&cinfo);
    jpeg_destroy_decompress(&cinfo);
    fclose(infile);

    return 0;
}

int lcd_snap(const char *pjpg_name, unsigned char quality)
{
    long jpeg_size;
    struct jpeg_compress_struct jcs;
    struct jpeg_error_mgr jem;

    /*wb 只写打开或新建一个二进制文件；只允许写数据 */ 
    FILE *pjpg_file = fopen(pjpg_name, "wb");

    if (pjpg_file == NULL)
    {
        printf("fopen %s fail\n", pjpg_name);
        return -1;
    }

    JSAMPROW row_pointer[1];
    int row_stride = 0;

    /* 设置出错信息管理*/
    jcs.err = jpeg_std_error(&jem);

    /* 初始化压缩对象*/
    jpeg_create_compress(&jcs);

    /* 指定生成jpg输出的文件 */
    jpeg_stdio_dest(&jcs, pjpg_file);

    /* 获取屏幕信息*/
    struct fb_var_screeninfo info_var; 
    ioctl(g_fd_lcd, FBIOGET_VSCREENINFO, &info_var);

    /*设置生成图片的宽度与高度*/ 
    jcs.image_width = info_var.xres;    //设置生成图片的宽度
    jcs.image_height = info_var.yres;   //设置生成图片的高度
    jcs.input_components = 3;           //3个颜色通道
    jcs.in_color_space = JCS_RGB;       //颜色空间为RGB;
    jpeg_set_defaults(&jcs);

    /*设置生成图片的质量（即画质）*/    
    jpeg_set_quality(&jcs, quality, TRUE);

    /*开始执行压缩编码*/   
    jpeg_start_compress(&jcs, TRUE);

    /*行距，宽度x3*/   
    row_stride = jcs.image_width * 3;

    unsigned int i, j = 0;

    /* 通过堆分配内存空间，用于保存屏幕像素点 */  
    unsigned char *pbuf = calloc(1, jcs.image_width * jcs.image_height * 3);

    /* 访问g_fb内存映射的内容，逐个像素点保存*/  
    for (i = 0, j = 0; i < jcs.image_width * jcs.image_height * 3; i += 3, j++)
    {
        pbuf[i + 2] = (*(g_fb + j)) & 0xFF;         //蓝色分量
        pbuf[i + 1] = ((*(g_fb + j)) >> 8) & 0xFF;  //绿色分量
        pbuf[i] = ((*(g_fb + j)) >> 16) & 0xFF;     //红色分量
    }

    /* 对每一行RGB像素点进行压缩，并逐行写入到生成的jpg文件*/ 
    while (jcs.next_scanline < jcs.image_height)
    {
        
        row_pointer[0] = &pbuf[jcs.next_scanline * row_stride];

        jpeg_write_scanlines(&jcs, row_pointer, 1);
    }

    /* 完成压缩 */
    jpeg_finish_compress(&jcs);

    /* 销毁压缩用到的内存资源*/
    jpeg_destroy_compress(&jcs);

    /* 关闭保存生成的jpg文件*/
    fclose(pjpg_file);

    /* 释放pbuf指向的堆空间*/
    free(pbuf);

    return 0;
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

int main(int argc, char **argv)
{
    // 打开LCD设备
    lcd_open();

    // 屏幕显示红色
    lcd_clear(0xFF0000);

    // 屏幕截图，质量100（最高）
    lcd_snap("snap01.jpg", 100);


    //显示01.jpg
    lcd_draw_jpg("02.jpg",0,0);

    // 屏幕截图，质量100（最高）
    lcd_snap("snap02.jpg", 100);

    // 关闭LCD设备
    lcd_close();

    // 正确的返回
    return 0;
}