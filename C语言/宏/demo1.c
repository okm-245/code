#include <stdio.h>

// #define CONMECT(a,b)  a##
// #define PR(...)  printf(__VA_ARGS__)
#define DE_BUG 1
int main()
{
#if DE_BUG == 1
    printf("yes\n");
#elif DE_BUG == 2
    printf("no\n");
#else
    printf("%s_%d_%s\n", __FILE__, __LINE__, __FUNCTION__);
#endif
    return 0;
    // int n=CONMECT(12,34);

    // PR("%d\n",*i);
    // printf("%d\n",n);
    // PR("%d\n",n);
}