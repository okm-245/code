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
    system("clear");  // 清屏
    printf("正在加载游戏...\n");
    for (int i = 0; i < 5; i++)
    {
        printf(".");  // 逐次打印点，模拟加载过程
        fflush(stdout);  // 立即刷新输出缓冲区，确保点能及时显示
        usleep(500000);  // 暂停 0.5 秒
    }
    printf("\n");
}

// 显示开始界面
void showStartScreen()
{
    system("clear");  // 清屏
    printf("\033[33m===欢迎来到迷宫游戏!===\n");  // 以黄色显示欢迎信息
    printf("\033[33m===角色通过键盘控制键区的'上','下','左','右'控制===\n");  // 以黄色显示控制说明
    printf("\033[33m>>按Q键开始游戏<<\n");  // 以黄色显示提示开始游戏的按键
    printf("\033[33m>>按E键退出游戏<<\n");  // 以黄色显示提示退出游戏的按键
    getch();  // 获取一次按键输入（可能是为了防止画面一闪而过，等待用户有时间看到界面）
    while (1)
    {
        char choice = getch();  // 获取用户按键输入
        if (choice == 'E')
        {
            return; // 进入游戏（这里应该是代码逻辑错误，实际上应该不是进入游戏，而是退出显示开始界面函数，程序会继续执行后面的游戏逻辑）
        }
        else if (choice == 'Q')
        {
            printf("\033[31m你选择了退出游戏,再见！\n");  // 以红色显示退出信息
            exit(0); // 退出程序
        }
    }
}

int main(int argc, const char *argv[])
{
    char maze[10][10] = {
        {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
        {'#', ' ', '#', '#', '#', '#', '#', '#', '#', '#'},
        {'#', '@', '#', '#', '#', '#', '#', '#', '#', '#'},
        {'#', ' ', '#', ' ', ' ', ' ', '#', '#', '#', '#'},
        {'#', ' ', '#', ' ', '#', ' ', '#', ' ', ' ', '#'},
        {'#', ' ', '#', ' ', '#', ' ', '#', ' ', '#', '#'},
        {'#', ' ', '#', ' ', '#', ' ', '#', ' ', '#', '#'},
        {'#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', '#'},
        {'#', '#', '#', '#', '#', '#', '#', '#', ' ', '#'},
        {'#', '#', '#', '#', '#', '#', '#', '#', ' ', '#'},
    };
    // 记录角色的位置坐标
    char man_x = 2, man_y = 1;

    showLoadingAnimation();  // 显示加载动画
    showStartScreen();  // 显示开始界面
    // 记录时间
    time_t time_0 = time(NULL);

    for (;;)
    {
        // 清理屏幕
        system("clear");
        // 显示地图
        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                printf("\033[32m%c ", maze[i][j]);  // 以绿色显示迷宫地图中的字符
            }
            printf("\n");
        }
        if ('@' == maze[9][8])
        {
            printf("\033[34m游戏胜利!用时\033[31m%ld秒\n", time(NULL) - time_0);  // 以蓝色显示游戏胜利信息，红色显示用时
            break;  // 游戏胜利，跳出循环
        }

        // 获取方向键并处理
        switch (getch())
        {
        case 183: // 向上
            if (' ' == maze[man_x - 1][man_y])
            {
                maze[man_x][man_y] = ' ';
                maze[--man_x][man_y] = '@';
            }
            break;
        case 184: // 向下
            if (' ' == maze[man_x + 1][man_y])
            {
                maze[man_x][man_y] = ' ';
                maze[++man_x][man_y] = '@';
            }
            break;
        case 186: // 向左
            if (' ' == maze[man_x][man_y - 1])
            {
                maze[man_x][man_y] = ' ';
                maze[man_x][--man_y] = '@';
            }
            break;
        case 185: // 向右
            if (' ' == maze[man_x][man_y + 1])
            {
                maze[man_x][man_y] = ' ';
                maze[man_x][++man_y] = '@';
            }
            break;
        }
    }
    return 0;
}