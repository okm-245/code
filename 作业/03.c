#include<stdio.h>
void func(char*p)
{
    if(*p=='\0')
    {
        return ;
    }
    func(p+1);
    printf("%c",*p);
    
    return ;
}
int main(int argc,char const *argv[])
{
    char*msg="Hello";
    func(msg);
    printf("\n");
    return 0;
}