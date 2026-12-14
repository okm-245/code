#include <stdio.h>

// 枚举常量列表声明　　不占用内存空间
enum MIC { Open , Stop , Run  , Close } ;
// 以上语句 声明了一个枚举的列表
// open 的这就是 数字 0 
// Stop 的这就是 数字 1 
// Run  的这就是 数字 2 
// Close  的这就是 数字 3 
// 通过送一个单词来表示一个数字，可以提高程序的可读性， 而其具有一定的选择的范围限制


int main(int argc, char const *argv[])
{
    
    //　定义枚举类型变量　　分配内存空间
    enum MIC mic = 2 ;

    switch (mic)
    {
        case Open:
            printf("当前麦克风处于打开状态....\n");
            break;
        case Stop:
            printf("当前麦克风处于暂停状态....\n");
            break;
        case Run:
            printf("当前麦克风处于运行状态....\n");
            break;
        case Close:
            printf("当前麦克风处于关闭状态....\n");
            break;
        
        default:
            printf("当前麦克风处于未知状态....\n");
            break;
    }

    printf("Open:%d\n" , Open );
    printf("Stop:%d\n" , Stop );
    printf("Run:%d\n" , Run );
    printf("Close:%d\n" , Close );

    printf(":%d\n" , Close + Run ); 
    // 由此可以得出枚举列表中的数据可以参加整型的表达式的运算

    return 0;
}