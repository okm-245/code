#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
#include <stdio.h>

{
    int sum = 0;
    for (int i = 1; i <= 100; i++) 
    {
        sum += i;
    }
    printf("1到100的和为:%d\n", sum);
    return 0;
}
