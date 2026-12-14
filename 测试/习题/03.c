#include <stdio.h>
#include <stdint.h>

int main(int argc, char *argv[])
{
    uint64_t data = 0xFEDCBA0123456789;

    int zero = 0, one = 0;
    for (int i = 63; i >= 0; i--)
    {

        if (((data >> i) & 1) == 0)
            zero++;
        else if (((data >> i) & 1) == 1)
            one++;

        if ((i + 1) % 4 == 0)
            printf(" ");
        if ((i + 1) % 16 == 0)
            printf("\n");

        printf("%d", (data >> i & 1));
    }
    printf("\n");
    printf("\n");
    printf(" 0的数量:%d\n 1的数量:%d\n", zero, one);
    return 0;
}
// {
//     int a;
//     for(a=100;a<201;a++)
//     {
//         if(a%3!=0)
//         printf("%d ",a);
//     }
//     return 0;
// }