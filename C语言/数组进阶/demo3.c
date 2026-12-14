#include <stdio.h>

int main(int argc, char **argv)
{
 int num = 0 ;
 printf("please input number:\n");
 scanf( "%d" , &num );
     
    //int arr[num] ={1,2,3,4,5}; //不能这么初始化，编译阶段数组的长度是不确定的
 int arr[num] ;
 for(int i=0; i<num; i++)
 {
  arr[i]=i;
  printf("%d ",arr[i]);
 }
 return 0;
}