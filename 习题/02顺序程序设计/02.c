#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    int a = 1000;
    double r1;
    double r2;
    double r3;
    printf("工行r1=%.2f\n", a * 0.003+a);
    printf("建行r1=%.2f\n", a * 0.003+a);
    printf("工行r2=%.2f\n", a * 0.0175+a);
    printf("建行r2=%.2f\n", a * 0.0175+a);
    printf("工行r3=%.2f\n", (a * 0.0175 + a) * (0.0175+1));
    printf("建行r3=%.2f\n", (a * 0.0175 + a) * (0.0175+1));
  

    // 没有错误，正确的返回
    return 0;
}