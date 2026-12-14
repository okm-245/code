#include <stdio.h>

// ./a.out < my.txt 
int main(void)
{
    char buf[1024] = {0};

    // 从标准输入设备中获取内容，存入到buf中
    fgets(buf, 1024, stdin);

    printf("buf = %s\n", buf);

    return 0;

}