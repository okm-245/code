#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])

   {
    char a;
    char b;
    printf("输入一个字符：");
    scanf("%c",&a);

    if(a>='A'&&a<='Z')
    {
        b=a+32;
        
        printf("%c\n",b);
    
}
else if(a>='a'&&a<='z')
{
printf("%c\n",a);
}
else 
{
printf("输入为其他字符\n");
}

    // 没有错误，正确的返回
    return 0;
}