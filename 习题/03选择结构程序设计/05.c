#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    int w, s, p;
    double f, d;
    p=3;
    printf("输入货物重量:");
    scanf("%d", &w);
    printf("输入距离:");
    scanf("%d", &s);

    if (s < 250)
        printf("总运费f=%.2f\n", f = p * w * s );

    if (250 <= s&&s < 500)
        printf("总运费f=%.2f\n", f = p * w * s * (1 - 0.02));

    if (500 <= s&&s < 1000)
        printf("总运费f=%.2f\n", f = p * w * s * (1 - 0.05));

    if (1000 <= s &&s< 2000)
        printf("总运费f=%.2f\n", f = p * w * s * (1 - 0.08));

    if (2000 <= s &&s< 3000)
        printf("总运费f=%.2f\n", f = p * w * s * (1 - 0.10));

    if (s >= 3000)
        printf("总运费f=%.2f\n", f = p * w * s * (1 - 0.15));

        return 0;
}