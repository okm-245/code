#include <stdio.h>
void exchange_1(int num1, int num2)
{
    int tmp;
    tmp = num1;
    num1 = num2;
    num2 = tmp;
}

void exchange_2(int *num1, int *num2)
{
    int tmp;
    tmp = *num1;
    *num1 = *num2;
    *num2 = tmp;
}

int main(int argc, char const *argv[])
{
    int i = 100, j = 200;


    /* 值传递，不能数据交换，i和j的值没有变化 */
    exchange_1(i, j);
    
    printf("i=%d,j=%d\n", i, j);

    /* 地址传递，能数据交换，i和j的值都变化 */
    exchange_2(&i, &j);
    printf("i=%d,j=%d\n", i, j);

    return 0;
}