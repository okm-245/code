#include<stdio.h>//printf函数
#include<unistd.h>//exec函数
#include<stdlib.h>//exit函数
#include<sys/types.h>//wait函数 fork函数
#include<sys/wait.h>

int main(int argc, char const *argv[])
{
    //参数个数判断
    if(argc!=2)
    {
        printf("传入参数个数有误，请重新输入！\n");
    }

    //传入参数变量名打印
    for(int i=0;i<2;i++)
    {
        printf("argv[%d]=%s\n",i,argv[i]);
        sleep(1);
    }

    //程序退出
    exit(88);
}