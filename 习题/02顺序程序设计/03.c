#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    char a;
    printf("输入一个大写字母：");
    scanf("%c", &a);
    printf("输出的小写字母：%c\n",a+32);

    // 没有错误，正确的返回
    return 0;
}