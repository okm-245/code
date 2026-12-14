#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    int buf[] = {2, 5, 3, 1, 4, 9, 6, 7, 0, 8};
    int i=0,j=0,k=0,m=0,tmp=0;
    for (i = 0; i < 9; i++)
    {
        for (j = 0; j < 9 - i; j++)
        {
            if (buf[j] > buf[j + 1])
            {
                tmp = buf[j];
                buf[j] = buf[j + 1];
                buf[j + 1] = tmp;
                k++;
                printf("count:%d\n", k);
                for (m = 0; m < 10; m++)
                {
                    printf("%d ", buf[m]);
                }
                printf("\n");
            }
        }
    }

    // 没有错误，正确的返回
    return 0;
}