#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int func1(void)
{
    return (0x12 << 8) | 0x34;
}
char *func2(void)
{
    static char buf[2] = {0x12, 0x34};
    return buf;
}
char *func3(void)
{
    // char *buf=malloc(2);
    char *buf;
    buf[0] = 0x12;
    buf[1] = 0x34;
    return buf;
}
int main(int argc, char const *argv[])
{
    int ret;
    char *p;
    ret = func1();
    printf("ret = %#X\n", ret);
    p = func2();
    printf("p[0]=%#X,p[1]=%#X\n", p[0], p[1]);
    p = func3();
    printf("p[0]=%#X,p[1]=%#X\n", p[0], p[1]);
    free(p);

    return 0;
}