#include <stdio.h>
#include <stdbool.h>
#include <string.h>
int main(int argc, char **argv)
{
int a=100;
int b=100U;
int c=100L;
int d=100LL;

printf("a=%d b=%d c=%d d=%d\n",a,b,c,d);
printf("sizeof (100)=%ld\n",sizeof (100));
printf("sizeof (100U)=%ld\n",sizeof (100U));
printf("sizeof (100L)=%ld\n",sizeof (100L));
printf("sizeof (100LL)=%ld\n",sizeof (100LL));

}