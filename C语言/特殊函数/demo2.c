#include <stdio.h>

void func (int num)
{
    if(num<1)
    {
        return ;
    }
    func(num-1);
    
    printf("%d\n",num);
}
int main(int argc,char const *argv[])
{
    func(3);
    return 0;
}