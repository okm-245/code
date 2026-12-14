#include <stdio.h>
int main(int argc, char const *argv[])
{
    int a = 0x80000000;
   unsigned b = 0x80000000;;
   
    printf("a=%d sizeof(a)=%ld\n",a, sizeof(a));
    printf("b=%u sizeof(b)=%ld\n", b,sizeof(b));
    
    return 0;
}