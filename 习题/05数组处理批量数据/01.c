#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    int a[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    for (int i = 9; i>=0; i--)
    {
        printf("a[%d]=%d\n",i,a[i]);
    }
    

    // 没有错误，正确的返回
    return 0;
}