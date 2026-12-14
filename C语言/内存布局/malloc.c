#include <stdio.h>
#include <stdlib.h>

int main(int argc, char const *argv[])
{
    int * p = NULL ;//定义一个整型指针，让它指向空
    p = (int *)malloc(4);  //向系统申请４个字节的堆空间内存，并让指针p指向它

    *p = 1024 ; //　把1024转换成二进制并存入到　p 所指向的堆空间中

    printf("%d\n" , *p);  

    // 释放堆空间内存
    free( p ) ;

    return 0;
}