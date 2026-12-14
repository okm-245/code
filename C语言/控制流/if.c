#include <stdio.h>
//包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
     char ch = 0; // 定义一个字符型的变量并初始化为结束符

    // 从键盘获取一个字符
    scanf("%c" , &ch);

    if ( ch >= 65  && ch <= 90 )
    {
        printf("当前输入的是大写字母...\n");
    }

    else if ( ch >= 97  && ch <= 122 )
    {
        printf("当前输入的是小写字母...\n");
    }
    else if (ch >= 48 && ch <= 57)
    {
        printf("当前输入的是一个数字...\n");
    }
    else {
        printf("当前输入的是一个符号...\n");
    }
 
    // 没有错误，正确的返回
    return 0;
}