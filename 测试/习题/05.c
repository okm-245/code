#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    int a[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
   
    printf("a[10]:%d\n", a[9],a[8],a[7],a[6],a[5],a[4],a[3],a[2],a[1],a[0],);
    // 没有错误，正确的返回
    return 0;
}