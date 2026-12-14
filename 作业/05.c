#include <stdio.h>  // 引入标准输入输出库
#include <stdarg.h> // 引入可变参数处理库

// 定义一个自定义的printf函数，接受一个格式字符串和可变数量的额外参数
void myprintf(const char *format, ...)
{
    char buffer[256]; // 定义一个字符数组作为缓冲区，用于存储格式化的字符串
    va_list args;     // 定义一个va_list类型的变量，用于存储额外的参数

    // 初始化args变量，使其指向可变参数列表中的第一个参数
    va_start(args, format);

    // 使用vsprintf函数将格式字符串和额外的参数格式化，并将结果存储在buffer中
    // 注意：这里假设buffer足够大以存储格式化后的字符串，实际使用中可能需要动态分配内存
    vsprintf(buffer, format, args);

    // 使用printf函数打印出"[TWon] "前缀和buffer中存储的格式化字符串
    printf("[TWon] %s", buffer);

    // 清理可变参数列表
    va_end(args);
}

int main()
{
    // 调用myprintf函数，传入一个格式字符串和一个整数参数
    // myprintf会将这些参数按照格式字符串进行格式化，并打印出"[TWon] Hello World 100\n"
    myprintf("Hello World %d\n", 100);

    return 0; // 程序正常结束
}