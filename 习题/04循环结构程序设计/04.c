#include <stdio.h>
 //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
   int a;
    for(a=100;a<201;a++)
    {
        if(a%3!=0)
        printf("%d ",a);
    }
    return 0;
}