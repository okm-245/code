#include <stdio.h>// 包含头文件：当前stdio.h提供printf函数使用
#include <string.h>//string.h提供strcmp函数的使用


/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    char command[100];
    while (1)//死循环
    {
        printf("Enter a coommand('exit' to quit):");
        fgets(command, sizeof(command), stdin);
        if (strcmp(command, "exit\n") == 0)
        {
            printf("Exting...|n");
            break;//退出死循环
        }
        else
        {
            printf("Received command:%s", command);
        }
    }
    return 0;
}
// 实现大小写字母的输出
//{
//     char a = 'A';
//     printf("while:\n");

//     while (a <='z')
//     {
//         if ((a >= 'A' && a <= 'Z') || (a >= 'a') && a <= 'z')
//             printf("%c ", a);
//         a++;
//     }
//     printf("\n\n");

//     printf("do while:\n");
//     a = 'A';
//     do
//     {

//         if ((a >= 'A' && a <= 'Z') || (a >= 'a') && a <= 'z')
//             printf("%c ", a);
//         a++;
//     } while (a <= 'z');

//     return 0;
// }