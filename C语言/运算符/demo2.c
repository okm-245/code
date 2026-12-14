#include <stdio.h>
#include <stdbool.h>

int main(int argc, char **argv)

{
    int a = 1;
    int b = 0;
    if (a && b)
    {
        printf("ok\n");
    }
    else
    {
        printf("no\n");
    }
    if (a || b)
    {
        printf("ok\n");
    }
    else
    {
        printf("no\n");
    }
        return 0;
    }