#include <stdio.h>
#include <stdlib.h>


// 结构体变量类型声明
struct arr_zero
{
    int num ;
    char c ;
    float f ;
    //.........
    char  arr [0];
};

int main(int argc, char const *argv[])
{

    struct arr_zero data; 

    // 定义一个结构体类型的指针 p  并且向系统申请 sizeof( struct arr_zero ) 在额外增加10个字节
    // 额外分配的内存可以通过 arr 来使用即p->data[0] ~ p->data[9]。
    struct arr_zero *p = malloc(sizeof( struct arr_zero ) + 10 ) ; 

    data.num = 123;
    data.f = 2134.2134;
    
    // 一下则是通过零长数组进行越界访问合法申请的内存区域
    data.arr[0] = 'H';
    data.arr[1] = 'e'; 
    data.arr[2] = 'l'; 
    data.arr[3] = 'l'; 
    data.arr[4] = 'o';
    data.arr[5] = '\0'; 

    printf("%s\n" , data.arr);

    return 0;
}