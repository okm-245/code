#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])

{
    int sum = 0;
    int i=0;
    do
    {
        
        sum += i;
        i++;
    } while (i <= 100);


    printf("1到100的和为:%d\n", sum);
    return 0;
}