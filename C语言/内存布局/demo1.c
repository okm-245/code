#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用
#include <string.h>
/*主函数，是程序入口*/

int global_count = 0;

void increment_global_count()
{
    global_count++;
    printf("Global count: %d\n", global_count);
}

int main()
{
    increment_global_count();
    increment_global_count();
    increment_global_count();
    global_count++;
    printf("Global count: %d\n", global_count);
    return 0;
}