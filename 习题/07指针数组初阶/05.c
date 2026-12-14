#include<stdio.h>
int main(int argc,char*argv[])
{
    int a[]={1,2};
    int b[]={3,4};
     int size = sizeof(a) / sizeof(a[0]);
     int c[size];
    for(int i=0;i<size;i++)
    {
        c[i]=a[i]+b[i];
    }
     printf("c:");

    for(int i=0;i<size;i++)
    {
        printf("%d",c[i]);
    }
    printf("\n"); 
    return 0;
}
// #include <stdio.h>  
  
// int main() {  
//     // 定义并初始化两个数组  
//     int array1[] = {1, 2, 3, 4, 5};  
//     int array2[] = {5, 4, 3, 2, 1};  
  
//     // 计算两个数组的长度（假设它们长度相同）  
//     int size = sizeof(array1) / sizeof(array1[0]);  
  
//     // 创建一个数组来存储相加的结果  
//     int sumArray[size];  
  
//     // 遍历数组并相加  
//     for(int i = 0; i < size; i++) {  
//         sumArray[i] = array1[i] + array2[i];  
//     }  
  
//     // 打印结果数组  
//     printf("Result of addition:\n");  
//     for(int i = 0; i < size; i++) {  
//         printf("%d ", sumArray[i]);  
//     }  
//     printf("\n");  
  
//     return 0;  
// }