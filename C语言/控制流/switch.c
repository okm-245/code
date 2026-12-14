#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    int a =25;
    switch (a)

    {
    case 10:
        printf("a=10\n");
        break;
    case 20 ... 30:
        printf("20<=a<=30\n");
        break;
    default:
        printf("a is other\n");
        break;
    }

    // 没有错误，正确的返回
    return 0;
}