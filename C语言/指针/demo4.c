#include <stdio.h>


int main(int argc,char **argv)
{
    int a = 0x12345678;
    int *p=&a;
    printf("&a=%p\n",&a);
    printf("p=%p\n",p);
    printf("&p=%p\n",&p);

    return 0;
}