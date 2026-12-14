#include <stdio.h>
#include <string.h>
#include <stdlib.h>
void func1(int msg[]) // 看似数组传递，实际上已经退化为指针
{
    int i;
    for (i = 0; i < 10; i++)
    {
        msg[i] = i;
    }
    printf("func1 sizeof(msg)=%ld\n", sizeof(msg));
}
void func2(int *msg)
{
    int i;
    for (i = 0; i < 10; i++)
    {
        msg[i] = 55;
        //*(msg+i)=55;
    }
    printf("func2 sizeof(msg)=%ld\n", sizeof(msg));
}
int main(int argc, char const *argv[])
{
    int i;
    int msg[10] = {0};

    func1(msg);
    for (i = 0; i < 10; i++)
    {
        printf("msg[%d]=%d\n", i, msg[i]);
    }
    func2(msg);
    for (i = 0; i < 10; i++)
    {
        printf("msg[%d]=%d\n", i, msg[i]);
    }
    return 0;
}