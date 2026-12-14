#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    float a;

    printf("输入华氏度：");
    scanf("%f",&a);
    printf("摄氏度：%.1f\n",a=(a-32)/1.8);
    
    // 没有错误，正确的返回
    return 0;
}