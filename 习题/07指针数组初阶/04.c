#include <stdio.h>
int main ()
{
    int *p;
    int a[2][2]={1,2,3,0};
    p=a[0];
    printf("%d %d\n",*p,*p+1);
}