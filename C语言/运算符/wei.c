#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/*主函数，是程序入口*/
int main(int argc, char **argv)
{
     int a=4080;
    
 /* 1<<n,就是第n位置1 */
 printf("1<<20 = %d\n",1<<20);
 printf("1<<23 = %d\n",1<<23);
    
 /* 位或，只要有1就会置1 */
 a = a | (1<<23);
 a = a | (1<<20);
    
 /* 将a变量的bit4清零 */
 a = a & ~(1<<4);
    
  /* 将a变量的bit8清零 */
 a = a & ~(1<<8);

 printf("a=%d\n",a);
    
 return 0;
}
/*
{
    unsigned short a = 0x1234;
    unsigned char b;
    unsigned char c;

    b = a & 0xFF;
    printf("a=0x%02x\n", b);

    c = a >>8;
    printf("c=0x%02x\n", c);
    /* 没有错误，正确的返回 
    return 0;
}
*/