#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    int a = 0;
    for (a = 1; a <= 10; a++)
    {
        if (a % 2==0)
            continue; // 重新新的一轮循环，下方的代码不会执行
        printf("%d ", a);
        printf("\n");
    }

    return 0;
}