#include<stdio.h>
#define MAX(a,b)  a>b?a:b
#define ADD(a,b)  a+b
#define sum(a,b)  a*b
int main(int argc, char const *argv[])
{
    int c=MAX(100,200);
    int d=ADD(2,3);
    int i=sum(1+2,3);
    printf("c:%d\n" , c ); // PI 将会在预处理阶段被直接进行文本替换
    printf("d:%d\n" , d );
     printf("i:%d\n" , i );
    return 0;
}