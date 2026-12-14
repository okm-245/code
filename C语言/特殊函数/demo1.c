#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用
#include<string.h>
/*主函数，是程序入口*/
 extern   int add(int a,int b);
int main(int argc, char *argv[])
{
    
    
    printf("The sum is %d\n", add(100,200));
    return 0;
}
