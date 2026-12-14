#include <stdio.h>


int main(int argc, char const *argv[])
{
     
    // 定义一个指针数组  ,该数组中存放了50个指针
    int *arr[50] = {NULL} ;

    int a = 100 ;
    int b = 250 ;
    int c = 350 ;
    int d = 450 ;

    printf("&a:%p\n" , &a);
    printf("&b:%p\n" , &b);
    printf("&c:%p\n" , &c);
    printf("&d:%p\n" , &d);


    // 分别让数组中的前4个指针赋值分别指向  abcd 4个数据的地址
    arr[0] = &a ;  
    *(arr+1) = &b ;
    *(2+arr) = &c ;
    3[arr] = &d ;

    for (int i = 0; i < 50; i++)
    {
        if (arr[i] != NULL)
        {
            //  arr[i] 得到的是数组中的某一个元素的值（一个指针）
            // *arr[i] 通过数组中某一个元素（指针）来访问该元素所指向的内存
            printf("arr[%d]:%p:%d\n" , i , arr[i] , *arr[i]);
        }
        
    }
    return 0;
}
