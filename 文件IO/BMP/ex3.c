#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/mman.h> 
#include <linux/fb.h>

typedef short WORD;
typedef int DWORD;
typedef long LONG;

typedef struct tagBITMAPFILEHEADER
{
	WORD bfType;	  //位图文件的类型，必须为BM(1-2字节）
	DWORD bfSize;	  //位图文件的大小，以字节为单位（3-6字节，低位在前）
	WORD bfReserved1; //位图文件保留字，必须为0(7-8字节）
	WORD bfReserved2; //位图文件保留字，必须为0(9-10字节）
	DWORD bfOffBits;  //位图数据的起始位置，以相对于位图（11-14字节，低位在前）
					  //文件头的偏移量表示，以字节为单位
} __attribute__((packed)) BITMAPFILEHEADER;

typedef struct tagBITMAPINFOHEADER
{
	DWORD biSize;	 //本结构所占用字节数（15-18字节）
	LONG biWidth;	 //位图的宽度，以像素为单位（19-22字节）【*】
	LONG biHeight;	 //位图的高度，以像素为单位（23-26字节）【*】
	WORD biPlanes;	 //目标设备的级别，必须为1(27-28字节）
	WORD biBitCount; //每个像素所需的位数，必须是1（双色），（29-30字节）【*】
	// 4(16色），8(256色）16(高彩色)或24（真彩色）之一
	DWORD biCompression; //位图压缩类型，必须是0（不压缩），（31-34字节）
	// 1(BI_RLE8压缩类型）或2(BI_RLE4压缩类型）之一
	DWORD biSizeImage;	  //位图的大小(其中包含了为了补齐列数是4的倍数而添加的空字节)，以字节为单位（35-38字节）
	LONG biXPelsPerMeter; //位图水平分辨率，每米像素数（39-42字节）
	LONG biYPelsPerMeter; //位图垂直分辨率，每米像素数（43-46字节)
	DWORD biClrUsed;	  //位图实际使用的颜色表中的颜色数（47-50字节）
	DWORD biClrImportant; //位图显示过程中重要的颜色数（51-54字节）
} __attribute__((packed)) BITMAPINFOHEADER;

static int *g_pfb;
static int g_fd_lcd;

int lcd_open(void)
{

	//以可读可写的方式，打开LCD设备
	g_fd_lcd = open("/dev/fb0", O_RDWR);

	if (g_fd_lcd < 0)
	{
		printf("open lcd fail\n");

		return -1;
	}

	g_pfb = mmap(NULL,					 //映射区的起始地址是由系统自动分配
				 800 * 480 * 4 * 3,		 //需要映射区的大小(填写文件大小)
				 PROT_READ | PROT_WRITE, //映射区的保护形式既可读又可写
				 MAP_SHARED,			 //共享，把对内存的访问复制到文件
				 g_fd_lcd,				 //需要映射的文件描述符
				 0);					 //文件的偏移量 0 就是不需要偏移;如果需要偏移，是内存大小的倍数

	if (g_pfb == MAP_FAILED)
	{
		printf("mmap fail\n");

		return -1;
	}

	return 0;
}

void lcd_close(void)
{
	//解除内存映射
	if (g_pfb)
		munmap(g_pfb, 800 * 480 * 4);

	//关闭lcd设备
	if (g_fd_lcd > 0)
		close(g_fd_lcd);
}

void lcd_draw_point(int x, int y, unsigned int color)
{
	*(g_pfb + y * 800 + x) = color;
}

int lcd_draw_bmp(int x, int y, const char *path_name)
{

	int fd_bmp;

	//以只读的方式，打开位图
	fd_bmp = open(path_name, O_RDONLY);

	if (fd_bmp < 0)
	{
		printf("open %s fail\n", path_name);

		return -1;
	}

	//位图文件头
	BITMAPFILEHEADER file_head;

	int ret = read(fd_bmp, &file_head, sizeof(file_head));
	printf("位图文件大小:%d\n", file_head.bfSize);

	//位图信息段
	BITMAPINFOHEADER info_head;
	ret = read(fd_bmp, &info_head, sizeof(info_head));
	printf("位图的尺寸[%d x %d]\n", info_head.biWidth, info_head.biHeight);
	printf("位图的色深%d\n", info_head.biBitCount);

	//定义位图显示的起始坐标和结束坐标
	int x_s = x;
	int y_s = y;
	int x_e = x_s + info_head.biWidth;
	int y_e = y_s + info_head.biHeight;

	int bmp_rgb_size = info_head.biWidth * info_head.biHeight * 3;

	unsigned char bmp_buf[bmp_rgb_size];
	unsigned char *pbmp_buf = bmp_buf;

	//读取RGB数据
	ret = read(fd_bmp, pbmp_buf, bmp_rgb_size);
	printf("成功读取到RGB数据，总共读取到%d字节\n", ret);

	//不再使用该图片，就关闭
	close(fd_bmp);

	int x_pos, y_pos;

	int red, green, blue;
	int color;

	//自下而上来显示RGB每一行的图像数据
	for (y_pos = y_e - 1; y_pos >= y_s; y_pos--)
	{
		for (x_pos = x_s; x_pos < x_e; x_pos++)
		{
			blue = *pbmp_buf++;
			green = *pbmp_buf++;
			red = *pbmp_buf++;

			color = (red << 16) | (green << 8) | blue;

			//显示某位置的像素点
			lcd_draw_point(x_pos, y_pos, color);
		}
	}

	return 0;
}

int main(int argc, char **argv)
{
	//打开LCD设备
	lcd_open();

	//获取可变属性
    struct fb_var_screeninfo info_var; 
    ioctl(g_fd_lcd, FBIOGET_VSCREENINFO, &info_var);



	//向缓冲区预存3张图片
	lcd_draw_bmp(0, 0, "1.bmp");
	lcd_draw_bmp(0, 480, "2.bmp");
	lcd_draw_bmp(0, 960, "3.bmp");
	while (1)
	{
        //设置可见区起始坐标(0,0)
        info_var.xoffset = 0;
        info_var.yoffset = 0;
        ioctl(g_fd_lcd, FBIOPAN_DISPLAY, &info_var);

        sleep(1);

        //设置可见区起始坐标(0,480)
        info_var.xoffset = 0;
        info_var.yoffset = 480;
        ioctl(g_fd_lcd, FBIOPAN_DISPLAY, &info_var);

        sleep(1);

        //设置可见区起始坐标(0,960)
        info_var.xoffset = 0;
        info_var.yoffset = 960;
        ioctl(g_fd_lcd, FBIOPAN_DISPLAY, &info_var);

        sleep(1);
	}

	//关闭LCD设备
	lcd_close();

	//正确的返回
	return 0;
}