#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>    //支持输入事件

const char *bmp_tbl[5]={"1.bmp","2.bmp","3.bmp","4.bmp","5.bmp"};


int lcd_draw_bmp(const char *bmp_path)
{
	unsigned char color_buf[800*480*4];
	unsigned char bmp_buf[800*480*3];
	int i=0,j=0;
	/* 以只读的方式访问bmp文件（提示：提前向开发板下载好bmp）　*/	
	int fd_bmp = open(bmp_path,O_RDONLY);
	
	if(fd_bmp == -1)
	{
		perror("open");
		return -1;
	}	
	
	/* 将文件读写指针指向到RGB数据的起始位置 */
	lseek(fd_bmp,54,SEEK_SET);
	
	
	/* 将所有的RGB数据读取出来 */
	read(fd_bmp,bmp_buf,800*480*3);
	
	
	close(fd_bmp);
	
	
	/* 打开lcd设备　*/
	int fd_lcd = open("/dev/fb0",O_RDWR);


	/* 若创建失败，返回值为-1，并通过perror函数打印出错误码　*/
	if(fd_lcd == -1)
	{
		perror("open");
		return -1;
	}
	
	
	for(i=0,j=0; i<800*480*4; i+=4,j+=3)
	{
		
		color_buf[i]  =bmp_buf[j];		//b
		color_buf[i+1]=bmp_buf[j+1];	//g	
		color_buf[i+2]=bmp_buf[j+2];	//r
		color_buf[i+3]=0;				//a
	}
	
	/* 向lcd设备写入颜色数据 */
	for(i=479; i>=0; i--)
		write(fd_lcd,&color_buf[800*i*4],800*4);
	
	for(i=479; i>=0; i--)
		write(fd_lcd,&color_buf[800*i*4],800*4);
	/*关闭文件　*/
	close(fd_lcd);	
	
	return 0;
}


int main(int argc, char **argv)
{  
	int fd_ts;
	int x=0,y=0;
	int x_press=0,y_press=0;

	int bmp_cur=0;
	struct input_event buf;

	//打开触摸屏设备
	fd_ts=open("/dev/input/event0",O_RDWR);

	if(fd_ts < 0)
	{
		printf("open ts error\r\n");		
		return -1;
	}

	lcd_draw_bmp(bmp_tbl[bmp_cur]);
	while(1)
	{
		//读取触摸屏设备的数据
		read(fd_ts, &buf, sizeof buf);
		
		//如果是绝对坐标值的事件类型
		if(buf.type == EV_ABS)
		{
			if(buf.code == ABS_X)
			{
				x = buf.value* 800/1024;
				printf("x=%d\n",x);
				
			}
			
			if(buf.code == ABS_Y)
			{
				y = buf.value* 480/600;
				printf("y=%d\n",y);
				
			}          
		}
		
		//判断当前点击操作是否已经释放【重点添加和修改】
		if(buf.type == EV_KEY && buf.code == BTN_TOUCH )
		{
			//松开
			if(buf.value == 0)
			{
				printf("x-x_press = %d\r\n",x-x_press);
				
				if(x-x_press>100)
				{
					//右滑
					printf("right slip\r\n");
					
					if(bmp_cur<4)
						bmp_cur++;	
						
					
				}

				if(x-x_press<-100)
				{
					//左滑
					printf("left slip\r\n");
					
					if(bmp_cur)
						bmp_cur--;					
				}


				if(y-y_press>100)
				{
					//下滑
					printf("down slip\r\n");
					bmp_cur=4;		
					
				}	


				if(y-y_press<-100)
				{
					//上滑
					printf("up slip\r\n");
					bmp_cur=0;		
					
				}					

				lcd_draw_bmp(bmp_tbl[bmp_cur]);
				
			}
			//按下
			else
			{
				x_press=x;
				y_press=y;		
			}
		}
	}

	//返回0是正确，没有错误，也就是的正确的返回
	return 0;  
}