#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    int test = 0x01020304;
    char *bytePtr = (char *)&test;
    if (*bytePtr == 0x01)
    {
        printf("Big Endian\n");
    }
    else if (*bytePtr == 0x04)
    {
        printf("Little Endian\n");
    }
    else
    {
        printf("Mixed Endian or unknown\n");
    }
    return 0;
}
