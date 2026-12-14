#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    int arr[5]={1,2,3,4,5};
    int *p=arr;
    int *p1=&arr+1;
    
    printf ("%d,%d,%d\n",*p,*(p1-1),*(p+1));
    return 0;
}