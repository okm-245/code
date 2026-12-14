#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{ 
    int a[2][3] = {{1, 2, 3}, {4, 5, 6}};

    printf("a[0][0]=%d\n", a[0][0]);
    printf("a[1][2]=%d\n", a[1][2]);

    int arr[3][5] = {{1, 2, 3, 4, 5}, {6, 7, 8, 9, 10}};

    printf("arr[1][0]=%d\n",arr[1][0]);
    printf("arr[1][4]=%d\n",arr[1][4]);
    printf("arr[2][0]=%d\n",arr[2][0]);
   
    // 没有错误，正确的返回
    return 0;
}