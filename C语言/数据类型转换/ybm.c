#include <stdio.h>
int main(int argc, char const *argv[])
{
    short a=32764;
    printf("short=%d\n",a);
    a=a+1;
    printf("short=%d\n",a);

    int b=2147483647;
    printf("int=%d\n",b);
    b=b+1;
    printf("int=%d\n",b);

    long c=9223372036854775807;
    printf("long=%ld\n",c);
    c=c+1;
    printf("long=%ld\n",c);

    long long d=9223372036854775807;
    printf("long long=%lld\n",d);
    d=d+1;
    printf("long long=%lld\n",d);

    return 0;
}