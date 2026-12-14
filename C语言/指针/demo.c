#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    //    int a=1;
    //    int *ptr=&a;
    //    printf("a的地址:%p\n",&a);
    //    printf("指针ptr的值:%p\n",ptr);
    // 
    int arr[10];
    int*p1=&arr[0];
    printf("p1:%p\n",p1);
    p1=arr;
    printf("p1:%p\n",p1);

    /* p2指向arr的基址+1位置处,arr为数组首元素的地址*/
    int *p2=arr+1;
    printf("p2:%p\n",p2);

    /* p3指向arr的基址+1*sizeof(arr)位置处，&arr是整个数组的地址*/
    int *p3=&arr+1;
    printf("p3:%p\n",p3);


    // 没有错误，正确的返回
    return 0;
}