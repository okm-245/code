#include <stdio.h>

// 函数原型
int add(int x, int y);
int subtract(int x, int y);
int multiply(int x, int y);
int divide(int x, int y);

// 数学函数实现
int add(int x, int y)
{
    return x + y;
}

int subtract(int x, int y)
{
    return x - y;
}

int multiply(int x, int y)
{
    return x * y;
}

int divide(int x, int y)
{
    if (y != 0)
    {
        return x / y;
    }
    else
    {
        printf("Error! Division by zero.\n");
        return 0; // 或者可以返回一个错误码，比如-1
    }
}

int main()
{
    // 函数指针数组
    int (*mathFuncs[4])(int, int) = {add, subtract, multiply, divide};

    int x = 100;
    int y = 5;
    int result;

    // 遍历函数指针数组并调用每个函数+
    for (int i = 0; i < 4; i++)
    {
        result = mathFuncs[i](x, y);
        printf("Result of function %d: %d\n", i + 1, result);
    }
    printf("mathFuncs[2](100, 5):%d\n", mathFuncs[0](100, 5));
    return 0;
}