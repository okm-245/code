#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
// int main(int argc, char *argv[])
int main(void) 
{
    
    long a[4] = { 1, 2,3, 4 };

    long *p1 = (long *)(&a + 1);
    long *p2 = (long *)((long)a + 1);
    printf("%lx\n", p1[-1]);
    printf("%lx\n", *p2);
    return 0;
}