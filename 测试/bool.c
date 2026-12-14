#include <stdio.h>
#include <stdbool.h>
#include <string.h>
int main(int argc, char **argv)
{

    bool a, b, c, d;
    a = 0;
    b = 123123; // 就算赋值为大于1的值，结果还是为1
    c = true;
    d = false;
    printf("a=%d b=%d c=%d d=%d\n", a, b, c, d);
    printf("sizeof(bool):%ld\n", sizeof(bool));
    printf("sizeof(a):%ld\n", sizeof(a));
    printf("sizeof(b):%ld\n", sizeof(b));
    printf("sizeof(true):%ld\n", sizeof(true));
    printf("sizeof(false):%ld\n", sizeof(false));

    printf("true:%d\n", true);
    printf("false:%d\n", false);
    return 0;
}
