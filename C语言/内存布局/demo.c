#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用
#include<string.h>
/*主函数，是程序入口*/
 int main(int argc, char **argv[])
 {
    
     char buf[10*1024*1024];
    memset(buf,'1',sizeof buf);
    printf("%s\n",buf);
    return 0;
 }
