#include <stdio.h>
int main(int argc, char const *argv[])
{
    int a = 100;
    short b = 0xFFFFFFFF;
    printf("sizeof a=%ld\n", sizeof a );
    printf("sizeof(a)=%ld\n", sizeof(a));
    printf("sizeof(int)=%ld\n", sizeof(int));
    printf("sizeof(long)=%ld\n", sizeof(long));
    printf("sizeof(float)=%ld\n", sizeof(float));
    printf("sizeof(short)=%ld\n", sizeof(short));
    return 0;
}