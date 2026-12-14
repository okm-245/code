#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
// {
//     int i = 0;
//     while (1) // 死循环
//     {
//         i = 0;
//         for (;;) // 死循环
//         {
//             printf("%d\n", ++i); // 先将i自加，再取值
//             if (i > 10)
//             {
//                 break; // 跳出当前for循环
//             }
//         }
//         if (i > 10)
//             break; // 跳出当前while(1)循环
//     }
//     printf("end\n");
//     return 0;
// }
{
    int a = 1;

    for (a = 1; a < 10; a++)
    {
        if (a == 8)

            goto end;
        printf("a:%d\n",a);
    }

end:

return 0;
}
