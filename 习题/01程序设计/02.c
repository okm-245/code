#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    int a = 10, b = 20, c;
    c = a + b;
    printf("两数之和c=%d\n", c);

    // 没有错误，正确的返回
    return 0;
}