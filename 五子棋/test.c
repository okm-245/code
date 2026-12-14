#include "test.h"
 
unsigned int *plcd = NULL;
 
/*
	Display:对应像素点画规定颜色
	参数：
		@color：想要的颜色
		@x：横坐标
		@y：纵坐标
	返回值：无
*/
void Display(int color, int x, int y)
{
	if(x >=0 && x<=800 && y>=0 && y<=480)
	{
		*(plcd +(800*y +x))= color;
	}
}
 
/*
	Lcd_Init:LCD屏初始化
	参数：无
	返回值：
		-1：初始化失败
*/
int Lcd_Init()
{
	int fd = open("/dev/fb0", O_RDWR);
	if(fd == -1)
	{
		perror("open error");
		return -1;
	}
	plcd = mmap(NULL, 800*480*4, PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0);
 
}
 
 
/*
	Dis_pic:显示图片
	参数：
		pic：图片路径
	返回值：
		-2：打开图片失败
*/
int Dis_pic(char *pic)
{
	int fd = open(pic, O_RDONLY);
	if(fd == -1)
	{
		perror("open error");
		return -2;
	}
	
	int width,heigh;
	short depth;
	lseek(fd, 0x12, SEEK_SET);
	read(fd, &width, 4);
	read(fd, &heigh, 4);
	lseek(fd, 0x1c, SEEK_SET);
	read(fd, &depth, 2);
	printf("%d %d %d\n", width,heigh,depth);
 
	int laizi = (4 - (width * depth / 8) % 4) % 4;
	unsigned char color_buf[heigh * (width * depth /8 + laizi)];//32 24
	char color_a = 0, color_r, color_g, color_b;//颜色分量
	unsigned int color;
	char *p = color_buf;
	lseek(fd, 0x36, SEEK_SET);
	int r;
	while(r != heigh * (width * depth /8 + laizi))
	{
		r = read(fd, color_buf, heigh * (width * depth /8 + laizi));
		printf("%d  %d\n", r,heigh * (width * depth /8 + laizi));
	}
	for(int i=heigh-1; i>=0; i--)
	{
		for(int j=0; j<width; j++)
		{
			color_b = *p++;
			color_g = *p++;
			color_r = *p++;
			if(depth ==32){color_a = *p++;}
			color = color_a << 24 | color_r << 16 | color_g << 8 | color_b;//屏幕需要的颜色
			Display(color, j, i);
		}
		p += laizi;
	}
	
}
 
 
 