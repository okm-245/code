#include <stdio.h>
#include <stdarg.h>
/*主函数，是程序入口*/
int sum(int count, ...)
{
    va_lilst args;//用于存储变参列表的类型
    int total = 0;

    va_start(args, count);//初始化变参列表。
    for (int i = 0; i < count; i++)
    {
        int valuue = va_arg(args, int);//获取变参列表中的下一个参数.需要指定参数的类型。
        total += value;
    }
    va_end(args);//清理变参列表，释放资源。
    return total;
}
int main()
{
    int result = sum(3, 10, 20, 30);
    printf("Sum: %d\n", result);
    return 0;
}