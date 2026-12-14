#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    int a[20]={1,1};

    for (int i = 2; i <20; i++)
    {

        a[i] = a[i- 1] + a[i - 2];
        
        printf("a[%d]=%d\n", i, a[i]);
    }

    // 没有错误，正确的返回
    return 0;
}