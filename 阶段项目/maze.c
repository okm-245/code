#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h> // 用于 usleep 函数实现加载效果
#include <getch.h>
// 创建一个 getch.h 文件，复制 getch.h 到 C 标准库中,加读权限,导入 getch.h 头文件，
// 使用 getch()函数获取键值 上：183 下：184 左：186 右：185

// 显示加载动画
void showLoadingAnimation()
{
	system("clear");
	printf("正在加载游戏...\n");
	for (int i = 0; i < 5; i++)
	{
		printf(".");
		fflush(stdout);
		usleep(500000);
	}
	printf("\n");
}

// 显示开始界面
void showStartScreen()
{
	system("clear");
	printf("\033[33m===欢迎来到迷宫游戏!===\n");
	printf("\033[33m===角色通过键盘控制键区的'上','下','左','右'控制===\n");
	printf("\033[33m>>按E键开始游戏<<\n");
	printf("\033[33m>>按Q键退出游戏<<\n");
	getch();
	 while (1)
    {
        char choice = getch();
        if (choice == 'E')
        {
            return; // 进入游戏
        }
        else if (choice == 'Q')
        {
            printf("\033[31m你选择了退出游戏,再见！\n");
            exit(0); // 退出程序
        }
    }
}



int main(int argc, const char *argv[])
{
	char maze[15][15] = {
		{'#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
		{'#', ' ', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
		{'#', '@', '#', '#', '#', '#', '#', ' ', ' ', ' ', '#', '#', '#', '#', '#'},
		{'#', ' ', '#', ' ', ' ', ' ', '#', ' ', '#', '#', '#', '#', ' ', '#', '#'},
		{'#', ' ', '#', ' ', '#', ' ', '#', ' ', ' ', '#', '#', '#', ' ', '#', '#'},
		{'#', ' ', '#', ' ', '#', ' ', '#', ' ', '#', '#', '#', ' ', ' ', '#', '#'},
		{'#', ' ', '#', ' ', '#', ' ', '#', ' ', '#', '#', '#', ' ', ' ', '#', '#'},
		{'#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
		{'#', '#', '#', '#', '#', '#', '#', '#', ' ', ' ', '#', '#', '#', ' ', '#'},
		{'#', '#', '#', '#', '#', '#', '#', '#', ' ', ' ', '#', '#', '#', ' ', '#'},
		{'#', '#', '#', '#', '#', '#', '#', '#', '#', '#', ' ', ' ', ' ', ' ', '#'},
		{'#', '#', ' ', ' ', ' ', ' ', '#', '#', '#', '#', ' ', ' ', '#', '#', '#'},
		{'#', '#', ' ', '#', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', '#', '#'},
		{'#', '#', ' ', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
		{'#', '#', ' ', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
	};
	// 记录角色的位置坐标
	char man_x = 2, man_y = 1;
	

	showLoadingAnimation();
	showStartScreen();
	// 记录时间
	//time_t time_0 = time(NULL);
	time_t time_0; // 初始不赋值
    int startTimer = 0; // 标志是否开始计时

	for (;;)
	{
		// 清理屏幕
		system("clear");
		// 显示地图
		for (int i = 0; i < 15; i++)
		{
			for (int j = 0; j < 15; j++)
			{
				printf("\033[32m%c ", maze[i][j]);
			}
			printf("\n");
		}
		if ('@' == maze[14][2])
		{
			if (startTimer) // 如果已经开始计时)
			{
				system("clear");
				printf("\033[34m游戏胜利!用时\033[31m%ld秒\n", time(NULL) - time_0);
			}
			break;
			
		}

		// 获取方向键并处理,上减下加，左减右加
		switch (getch())
		{
		case 183: // 向上
			if (' ' == maze[man_x - 1][man_y])
			{
				if (!startTimer) // 如果还未开始计时，按键按下时开始计时
                   {
                       time_0 = time(NULL);
                       startTimer = 1;
                   }
				maze[man_x][man_y] = ' ';
				maze[--man_x][man_y] = '@';
			}
			break;
		case 184: // 向下
			if (' ' == maze[man_x + 1][man_y])
			{
				if (!startTimer) // 如果还未开始计时，按键按下时开始计时
                   {
                       time_0 = time(NULL);
                       startTimer = 1;
                   }
				maze[man_x][man_y] = ' ';
				maze[++man_x][man_y] = '@';
			}
			break;
		case 186: // 向左
			if (' ' == maze[man_x][man_y - 1])
			{
				if (!startTimer) // 如果还未开始计时，按键按下时开始计时
                   {
                       time_0 = time(NULL);
                       startTimer = 1;
                   }
				maze[man_x][man_y] = ' ';
				maze[man_x][--man_y] = '@';
			}
			break;
		case 185: // 向右
			if (' ' == maze[man_x][man_y + 1])
			{
				if (!startTimer) // 如果还未开始计时，按键按下时开始计时
                   {
                       time_0 = time(NULL);
                       startTimer = 1;
                   }
				maze[man_x][man_y] = ' ';
				maze[man_x][++man_y] = '@';
			}
			break;
		}
	}
	return 0;
}