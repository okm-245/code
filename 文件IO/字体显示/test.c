#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>
#include <string.h>
#include "font.h"
#include "lcd.h"

unsigned int color_buf[800*480];


int main(int argc,char **argv)
{
	char buf[64]={0};

	unsigned int font_size=64;

	unsigned int cnt=0;
	



	//打开lcd设备
    lcd_open("/dev/fb0");
	
	//屏幕清屏
	lcd_clear(RGB(0,0,0));
	
	//选择字体
	lcd_font_select("/usr/share/fonts/simkai.ttf");

	lcd_draw_bmp("10.bmp",0,0);

	//保存好背景色
	int x,y;

	unsigned int *p=color_buf;

	for(y=200; y<200+font_size;y++)
	{
		for(x=300;x<LCD_WIDTH;x++)
		{
			*p=lcd_read_point(x,y);
			p++;
		}
	}

	while(1)
	{

		//sprintf(buf,"龙涛SB:%02d:%02d",cnt/60,cnt%60);
		sprintf(buf,"龙涛SB");

		
		//恢复背景色
		p=color_buf;

		for(y=200; y<200+font_size;y++)
		{
			for(x=300;x<LCD_WIDTH;x++)
			{
				lcd_draw_point(x,y,*p);
				p++;
			}
		}		

		//getColor为abgr颜色格式填写	
		lcd_draw_string(buf, 300, 200,getColor(0,0,255,255),font_size);

		cnt++;
		sleep(1);

	}


	
	
	lcd_close();
	
	return 0;
}
