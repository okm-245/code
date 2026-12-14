#include <stdio.h>
int main(int argc, char const *argv[])
{
    float a = 200.12345;
    double f = 200.12345;
    printf("a=%f\n", a);
    printf("f=%lf\n", f);
    printf("a=%.5f\n", a);
    printf("f=%.5lf\n", f);

    return 0;
}