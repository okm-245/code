#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    char msg[64]="Hello";
 int i;
    
    /* 方法1:for循环*/
 for(i=0; i<sizeof(msg)/sizeof(msg[0]); i++)
 {
  if(msg[i] == '\0')
   break;
 }
    
 /* 打印出有效字符串的长度 */
 printf("%d\n",i);
    
 /* 打印出真实字符串的长度 */
 printf("%d\n",i+1);

    /* 方法2:while循环*/  
    i=0;  
 while(msg[i]!='\0')
    {
   	 i++;            
    }
  
 /* 打印出有效字符串的长度 */
 printf("%d\n",i);
    
 /* 打印出真实字符串的长度 */
 printf("%d\n",i+1);
    
 return 0;
}
