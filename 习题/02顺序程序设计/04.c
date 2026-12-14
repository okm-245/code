#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    double a=3.141592;
   
    printf("%.2f\n",a);
    printf("%f\n",a);

    // 没有错误，正确的返回
    return 0;
}