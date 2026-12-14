#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    int arr[3][4] = {{1, 9, 5, 4}, {6, 3, 7, 11}, {8, 12, 10, 2}};
    int  i,j,a,b;
    int max=arr[0][0];
   for(i=0;i<3;i++)
   {
    for (j=0;j<4;j++)
    {
      if(max<arr[i][j])
      {
        max=arr[i][j];
        a=i;b=j;
        

      }
    }
    
   }

    printf("arr[%d][%d]:%d\n",a,b ,arr[a][b]);
    return 0;
}