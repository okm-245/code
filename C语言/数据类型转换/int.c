#include<stdio.h>
int main(int argc,char const *argv[])
{
   long int a=1000;
    int b=2000;

    printf("a:%#x,b:%d\n",a,b);
    a=b;
    b=3000;
    printf("a:%#x,b:%d\n",a,b);

    return 0;
    

}