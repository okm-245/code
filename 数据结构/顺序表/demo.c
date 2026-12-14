#include <stdio.h>
#include <errno.h>
#include <stdbool.h>
#include <stdlib.h>
typedef struct list
{
    int capacity;
    int last;
    int *data;
} List, *P_List;

P_List list_init(int max)
{
    P_List ptr = calloc(1, sizeof(List));
    ptr->data = calloc(max, sizeof(int));
    if (ptr->data == NULL)
    {
        printf("calloc error\n");
        return NULL;
    }
    ptr->capacity = max; // 设置容量为max
    ptr->last = -1;      // 设置当前下标值为-1，表示为空表
    return ptr;
}
bool ins_list(P_List ptr, int data)
{
    // 1. 判断管理结构体指针是否异常
    if (ptr == NULL)
    {
        printf("管理结构体异常,插入失败...\n");
        return false;
    }

    // 2. 检查当前顺序表是否已满
    if (ptr->capacity == (ptr->last + 1))
    {
        printf("当前顺序表已满...\n");
        return false;
    }

    ptr->last++;

    // 3. 把新的数据放入到当前下标值所在的位置
    *(ptr->data + ptr->last) = data;
    //*(p+i)=10;
    return true;
}
bool display_list(P_List ptr)
{
    // 1. 判断管理结构体指针是否异常
    if (ptr == NULL)
    {
        printf("管理结构体异常...\n");
        return false;
    }
    // 2. 判断顺序表是否为空
    if (ptr->last < 0)
    {
        printf("当前顺序表为空...\n");
        return false;
    }
    // 3. 遍历
    for (int i = 0; i <= ptr->last; i++)
    {
        printf("ptr->data[%d]:%d\n", i, ptr->data[i]);
    }
    return true;
}
bool list_destory(P_List ptr)
{
    if (ptr == NULL)
    {
        printf("管理结构体异常...\n");
        return false;
    }
    free(ptr->data);
    free(ptr);
    return true;
}

int main(int argc, char **argv[])
{
    P_List ptr = list_init(8);

    for (int i = 0; i <= 8; i++)
    {
        ins_list(ptr, i);
        // printf("ptr->data[%d]:%d\n", i, ptr->data[i]);
    }
    display_list(ptr);

    list_destory(ptr);
    return 0;
}