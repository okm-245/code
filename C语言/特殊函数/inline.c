#include <stdio.h>
static inline int func(int a,int b)
{
    printf("a+b:%d\n", a+b );
    return 0;
}
int main(int argc, char const *argv[])
{
    func(12,12);
    return 0;
}