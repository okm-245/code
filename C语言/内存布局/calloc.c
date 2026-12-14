#include <stdio.h>
#include <stdlib.h>
int main(void)
{
    int *p, *tmp;
    /* 在堆申请2块4个字节的内存空间 */
    p = calloc(2, 4);
    tmp = p;
    *p = 0x12345678;
    printf("*p=%#X\n", *p);
    p++;
    *p = 0x87654321;
    printf("*p=%#X\n", *p);
    /* 释放内存空间，要注意传递的地址为calloc返回的地址 */
    free(tmp);
    return 0;
}