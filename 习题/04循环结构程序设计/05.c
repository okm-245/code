#include <stdio.h>
 //包含头文件：当前stdio.h提供printf函数使用
#include <stdbool.h>
/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
 
        int i,j;
      for(i=100;i<=200;i++)
      {
      	for(j=2;j<i;j++)
      	{
      		if(i%j==0) break;
      	}
      	if(j>=i)                    //如果j>=i则为素数，并输出
      		printf(" %d",i);    // 用表格的形式输出结果
         
      }
      return 0;
        
    }

