#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    int a[3][5];
    //一  &a[2][3]
    printf("a[2][3]=%p\n",&a[2][3]);

    //二 &a[2][0] a[2]  *(a+2)
    int *p=&a[2][0];
    printf("a[2][0]:%p\n",p);
    int *p1=&a[2][3];
    printf("a[2][0]:%p\n",p1-3);
    printf("a[2]:%p\n",a[2]);

    
    //三 &a[0][0] a[0] *a

    printf("a[0][0]=%p\n",&a[0][0]);
    
    printf("a[0]:%p\n",a[0]);
    
    printf("a[0][0]:%p\n",i1-10);


    return 0;
}