#include <stdio.h>
#include <stdbool.h>

int main(int argc, char **argv)

{
    int a = 100;
    int b = 2;
    int f = 5.0;
    int l = 2.0;
    int s;
    float t;

    s = a / b;
    printf("s=%d\n", s);

    s = f % l;
    printf("s=%d\n", s);

    t = f / l;
    printf("t=%.1f\n", t);
    unsigned int k = 5;

    unsigned int d = (++k) + (++k) + (++k);

    printf("d=%d\n", d);

    return 0;
}