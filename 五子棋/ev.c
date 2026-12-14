#include "ev.h"
#include "test.h"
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
					Dis_pic("qi.bmp");//准备开始
					sleep(1);
					Dis_pic("tu.bmp");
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