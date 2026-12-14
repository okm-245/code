#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    int a[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int *b[3]; // 一维数组指针数组，每个指针指向二维数组a中的一维数组

    // 将数组b中的每个指针指向数组a中的每个一维数组
    for (int i = 0; i < 3; i++)
    {
        b[i] = a[i];
    }

    // 计算数组a的和
    int sum = 0;
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            sum += b[i][j];
        }
    }

    // 输出数组a的和
    printf("数组a的和为:%d\n", sum);

    return 0;
}
