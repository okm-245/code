#include <stdio.h>
#include <stdlib.h>

int main(int argc, char const *argv[])
{
    int *p = malloc(16);

    // 对原有的数据进行赋值
    for (int i = 0; i < 4; i++)
    {
        *(p + i) = i;
    }

    // 遍历显示所有现有数据
    for (int i = 0; i < 4; i++)
    {
        printf("p[%d]:%d\n", i, p[i]);
    }

    // 重新申请内存空间
    // 接收的返回值最好不要用原本的指针来指向新的内存，因为当失败的时候realloc会返回NULL
    // 导致原有的内存丢失，造成内存泄露
    int *ptr = realloc(p, 32);

    if (ptr == NULL)
    {
        printf("申请失败....\n");
    }
    else
    {
        printf("申请成功....\n");
        // free(p); // 由于realloc 在申请成功后会把你原有的指针所指向的内存进行释放不需要再手动释放
        p = NULL; // 若没有指向空那么p则变成一个野指针
    }

    // 打印重新申请前后的地址差异
    printf("p:%p:ptr:%p\n", p, ptr);

    // 即便入口地址发生了变化， realloc 也会帮你把所有的数据进行搬迁，
    // 原有的指针会被他释放掉
    for (int i = 0; i < 4; i++)
    {
        printf("p[%d]:%d\n", i, ptr[i]);
    }

    /* 使用完内存之后，要立即释放 */
    free(ptr);

    return 0;
}