#include<stdio.h>

union my
{
    short a;
    char b[2];
};
typedef union my MY;


int main(int argc,char const*argv[])
{
    MY my;
    my.a=0x1234;
    if(my.b[0]==0x34&&my.b[1]==0x12)
    {
        printf("小端模式\n");
    }
    else if(my.b[0]==0x12&&my.b[1]==0x34)
    {
        printf("大端模式\n");
    }
    else
    {
        printf("未知模式\n");
    }

    return 0;
}   