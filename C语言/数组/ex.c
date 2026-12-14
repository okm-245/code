#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    char arr[12] = "Hello,world。";
    int sum1 = 0, sum2 = 0, sum3 = 0, sum4 = 0, sum5 = 0;
    int file_size = 0;
    printf("输入:");
    scanf("%[^。]%c",&arr);
    for (int i = 0; arr[i] != '\0'; i++)
    {
        if (arr[i]==32)
        {
            sum1++;
        }
        if (i >= 65 && i <= 90)
        {
            sum2++;
        }

        if (i >= 97 && i <= 122)
        {
            sum3++;
        }
        if (i >= 48 && i <= 57)
        {
            sum4++;
        }
        else
        {
            sum5++;
        }
    }
    printf("输出:\n");
    printf("空格：%d\n", sum1);
    printf("大写字符：%d\n", sum2);
    printf("小写字符：%d\n", sum3);
    printf("数字：%d\n", sum4);
    printf("符号：%d\n", sum5);

    return 0;
}