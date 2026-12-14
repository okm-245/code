#include <stdio.h>
#include <stdbool.h>
#include <string.h>
int main(int argc, char **argv)
{

    char buf[100]="helloteacher.wen";
//  通过函数 strlen 来计算 buf 中的字符串的长度
//  作为表达式的右值赋值给左值len，因此  len 则是存储的 字符串buf 的长度
int len=strlen(buf);

// 输出为 12 
// 因此可以证明 strlen 在计算长度的时候没有计算 \0（遇到\0 就结束） 

printf("字符串长度为：%d\n",len);
   
        return 0;
}
