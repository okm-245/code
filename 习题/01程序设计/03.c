#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    int a, b;
    printf("输入第一个数:");
    scanf("%d", &a);
    printf("输入第二个数:");
    scanf("%d", &b);
    if (a > b)
    {
        printf("a大于b\n");
    }
    else if (a < b)
    {
        printf("a小于b\n");
    }
    else
    {
        printf("a等于b\n");
    }

    // 没有错误，正确的返回
    return 0;
}