#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用
#include<string.h>
/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    char msg [30] = "Hello Teacher.Wen" ;
    // "Hello Teacher.Wen" 是一个字符串常量，它存储在常量区 ，该区域的所有数据只允许读取不允许修改
    // 数组 msg 在定义的时候把常量区的内容 "Hello Teacher.Wen" 拷贝到了数组的内存空间中
    
msg[7] = 'z';
for(int i=0;i<strlen(msg);i++)
{
printf("%d ",msg[i]);
}

}