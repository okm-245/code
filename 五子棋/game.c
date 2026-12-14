#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>
#include <sys/mman.h>

extern unsigned int *plcd;
void Display(int color, int x, int y);
int Lcd_Init();
void Dis_wh();
int Dis_pic(char *pic);
void lineation();
void background();
void black(int a, int b);
void white(int a, int b);
int Get_ev(int *x,int *y);
void local_init();
void judge();

/*
	background:画棋盘背景色
	参数：无
	返回值：无
*/
void background()
{
	for(int i=0;i < 480; i++)
	{
		for(int j=0 ;j < 800; j++)
		{
			Display(0x8B4513, j, i);
		}
 
	}
 
}
 
/*
	lineation:画棋盘格
	参数：无
	返回值：无
*/
void lineation()
{
	for(int i=0;i < 480; i++)
	{
		if(i%40 == 0)//隔40像素点画行线
		{
			for(int j=0; j<680; j++)
			{
				Display(0x0, j, i);
			}
		}
	}
	for(int j=0 ;j < 700; j++)
	{
		if(j%40 == 0)//隔40像素点画列线
		{
			for(int i=0; i<480; i++)
			{
				Display(0x0, j, i);
			}
		}
	}
 
	for(int j=0; j<=800; j++)
	{
		for(int i=0; i<=480; i++)
		{
			if((j - 160)*(j - 160) + (i - 80)*(i - 80) <= 18 || (j - 160)*(j - 160) + (i - 400)*(i - 400) <= 18|| (j - 520)*(j - 520) + (i - 80)*(i - 80) <= 18|| (j - 520)*(j - 520) + (i - 400)*(i - 400) <= 18)//棋盘上的小黑点（用圆的公式）
			{
				Display(0x0, j, i);
			}
		}
	}
	
}
 
/*
	black:落子黑棋
	参数：
		@a:横坐标
		@b:纵坐标
	返回值：无
*/
void black(int a, int b)
{
	for(int j=0; j<=800; j++)
	{
		for(int i=0; i<=480; i++)
		{
			if((j - a)*(j - a) + (i - b)*(i - b) <= 18*18)
			{
				Display(0x0, j, i);
			}
		}
	}
}
 
/*
	white:落子白棋
	参数：
		@a:横坐标
		@b:纵坐标
	返回值：无
*/
void white(int a, int b)
{
	for(int j=0; j<=800; j++)
	{
		for(int i=0; i<=480; i++)
		{
			if((j - a)*(j - a) + (i - b)*(i - b) <= 18*18)
			{
				Display(0xffffff, j, i);
			}
		}
	}
}

/*
	position数组用来记录棋盘对应位置上是否落子
*/
int position[700][480];
 
/*
	win_black：黑子胜
	win_white：白子胜
	win：有一方胜
*/
int win_black,win_white,win;
 
/*
	local_init:棋盘上各点初始化（没有落子）
	参数：无
	返回值：无
*/
void local_init()
{	
	for(int i=40;i < 480; i+=40)
	{
		for(int j=40 ;j < 700; j+=40)
		{
			position[j][i]=0;
		}
	}
}
 
/*
	judge:判断是否胜利
	参数：无
	返回值：无
*/
void judge()
{
	for(int i=40;i < 480; i+=40)
	{
		for(int j=40 ;j < 700; j+=40)
		{
			/*
				判断五子连珠的8种情况
			*/
			if(position[j][i]==1 && position[j][i+40]==1 && position[j][i+80]==1 && position[j][i+120]==1 && position[j][i+160]==1){Dis_pic("over.bmp");win++;break;}
			if(position[j][i]==1 && position[j+40][i]==1 && position[j+80][i]==1 && position[j+120][i]==1 && position[j+160][i]==1){Dis_pic("over.bmp");win++;break;}
			if(position[i][j]==1 && position[i+40][j]==1 && position[i+80][j]==1 && position[i+120][j]==1 && position[i+160][j]==1){Dis_pic("over.bmp");win++;break;}
			if(position[i][j]==1 && position[i][j+40]==1 && position[i][j+80]==1 && position[i][j+120]==1 && position[i][j+160]==1){Dis_pic("over.bmp");win++;break;}
			if(position[j][i]==2 && position[j][i+40]==2 && position[j][i+80]==2 && position[j][i+120]==2 && position[j][i+160]==2){Dis_pic("over.bmp");win++;break;}
			if(position[j][i]==2 && position[j+40][i]==2 && position[j+80][i]==2 && position[j+120][i]==2 && position[j+160][i]==2){Dis_pic("over.bmp");win++;break;}
			if(position[i][j]==2 && position[i+40][j]==2 && position[i+80][j]==2 && position[i+120][j]==2 && position[i+160][j]==2){Dis_pic("over.bmp");win++;break;}
			if(position[j][i]==2 && position[i][j+40]==2 && position[i][j+80]==2 && position[i][j+120]==2 && position[i][j+160]==2){Dis_pic("over.bmp");win++;break;}
		}
	}
 
	for(int i=40;i < 480; i+=40)
	{
		for(int j=40 ;j < 700; j+=40)
		{
			if(position[j][i]==1 && position[j+40][i+40]==1 && position[j+80][i+80]==1 && position[j+120][i+120]==1 && position[j+160][i+160]==1){Dis_pic("over.bmp");win++;break;}
			if(position[j][i]==2 && position[j+40][i+40]==2 && position[j+80][i+80]==2 && position[j+120][i+120]==2 && position[j+160][i+160]==2){Dis_pic("over.bmp");win++;break;}
			
		}
	}
 
	for(int i=40; i < 480; i+=40)
	{
		for(int j=40;j < 700; j+=40)
		{
			
			if(position[j][i]==1 && position[j-40][i+40]==1 && position[j-80][i+80]==1 && position[j-120][i+120]==1 && position[j-160][i+160]==1){Dis_pic("over.bmp");win++;break;}
			if(position[j][i]==2 && position[j-40][i+40]==2 && position[j-80][i+80]==2 && position[j-120][i+120]==2 && position[j-160][i+160]==2){Dis_pic("over.bmp");win++;break;}
		}
	}
 
}
 
/*
	Get_ev:打开触摸屏，获取屏幕信息
	参数：
		@x:记录横坐标
		@y:记录纵坐标
	返回值：
		-1：打开屏幕失败
*/
int Get_ev(int *x,int *y)
{
	int fd = open("/dev/input/event0",O_RDONLY);//打开触摸屏
	if(-1 == fd)
	{
		perror("open error");
		return -1;//打开失败返回-1
	}
	struct input_event ev;
 
	/*
		x1：记录横坐标
		y1：记录纵坐标
		num：标记五子棋进行到哪一步了
		flag：决定是黑棋下还是白起下（1为白棋下，0为黑棋下）
	*/
	int x1,y1,num=0,flag=0;
	
	while(1)
	{
		read(fd, &ev, sizeof(ev));//读一个结构体的信息
		printf("ev_type = %d code = %d value = %d\n",ev.type,ev.code,ev.value);	//读到的东西打印出来，打印在SecureCRT交互界面
		if(ev.type == EV_ABS)//（绝对事件，如触摸屏的坐标）
		{
			if(ev.code == 0)//code为0表示得到的是x轴（横轴）坐标
			{
				x1 = ev.value * 800 /1024;
			}
			else//code为1表示得到的是y轴（纵轴）坐标
			{
				y1 = ev.value * 480 / 600;
			}
		}
		if(ev.type == EV_KEY && ev.code == 330 && ev.value == 1)//（按键事件，触摸触摸屏）
		{
			*x = x1;
			*y = y1;
		}
		if(ev.type == EV_KEY && ev.code == 330 && ev.value == 0)//（按键事件，离开触摸屏）
		{
			if(*x == x1 && *y == y1 )//触摸和离开位置一样，构成点击事件
			{
				//Dis_pic("bigan.bmp");
				if(num == 0)//如果还没进入过游戏，第一步，进入游戏阶段
				{
					background();
					lineation();
					Dis_pic("pic/game/qi.bmp");//准备开始
					sleep(1);
					Dis_pic("pic/game/fiarc.bmp");
					num++;//进入了下一步
				}
				else if(num == 1)//第二步，下棋阶段
				{
					for(int i=40;i < 480; i+=40)
					{
						for(int j=40 ;j < 700; j+=40)
						{
							if((x1 - j) * (x1 - j) + (y1 - i) * (y1 - i) <= 18*18 && flag == 0 && position[j][i]==0)//黑棋2
							{
								Dis_pic("s1.bmp");//白方走棋
								black(j, i);
								flag += 1;
								position[j][i]=2;
								judge();
								
							}
							else if((x1 - j) * (x1 - j) + (y1 - i) * (y1 - i) <= 18*18 && flag == 1 && position[j][i]==0)//白棋1
							{
								Dis_pic("s.bmp");//黑方走棋
								white(j, i);
								flag -= 1;
								position[j][i]=1;
								judge();
							}
							
						}
						if(win != 0)//有一方胜利
						{
							num++;//进入下一阶段
							win=0;
							local_init();
							flag=0;
							break;
						}
					}
				}
				else if(num == 2)//第三步，重新加载界面
				{
					Dis_pic("reload.bmp");
					num++;
				}
				else if(num == 3)//第四步，从头开始
				{
					Dis_pic("bigan.bmp");
					num=0;
				}
			}
			
		}
	}
	//点击 左滑 右滑 
 
}


 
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
 
 
 

int main()
{
	int x,y;//Get_ev的参数，x记录横坐标，y记录纵坐标
	Lcd_Init();
	Dis_pic("tu.bmp");
	local_init();
	Get_ev(&x,&y);
	
}