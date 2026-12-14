#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    char buf[] = "Hello";
    char arr[] = "World";
char * const p  = buf ;
printf("*(p+1)=%c\n",*(p+1));

*(p+1) = 'E' ;
printf("%s\n",buf);
return 0;
}