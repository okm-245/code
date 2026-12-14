#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    int a, b, c, d;

    printf("输入年份：");
    scanf("%d", &a);
    c = a % 4;
    b = a % 100;
    d = a % 400;
    if ((c == 0 &&b != 0)|| d == 0)
    {
        printf("a是闰年\n");
    }
    else
        printf("a不是闰年\n");
    return 0;
}