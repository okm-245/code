#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])

{
    int a;
    char A, B, C, D;
    printf("输入成绩：");
    scanf("%d", &a);

    if (a >= 85)
    {
        printf("成绩等级为：%c\n", 'A');
    }
    if (a >= 70 && a <= 84)
    {
        printf("成绩等级为：%c\n", 'B');
    }
    if (a >= 60 && a <= 69)
    {
        printf("成绩等级为：%c\n", 'C');
    }
    if (a <= 59)
    {
        printf("成绩等级为：%c\n", 'D');
    }
    return 0;
}