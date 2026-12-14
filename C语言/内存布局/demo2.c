#include <stdio.h>
int c ; // 全局变量  、 静态变量  未初始化 因此被存储与 .bss 段中
int d = 65 ; // 全局变量  、 静态变量 有初始化因此存储与 .data段中 
const int i = 66; //全局变量 、 静态变量，const关键字修饰变量i，存储在.rodata段中
const char arr[3]={'1','2','3'}; //全局变量 、 静态变量，const关键字修饰变量arr，存储在.rodata段中

int main()
{
    int a ;   // 局部变量 、自动化变量 、 临时变量
    static int b ; // 静态变量 、 静态局部变量 未初始化 因此被存储与 .bss 段中
    static int e =70 ; // 静态变量 、 静态局部变量 有初始化因此存储与 .data段 中 
    
    return 0;
}
int add(void)
{
    return (c+d);
}
