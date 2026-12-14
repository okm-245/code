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
    ptr->capacity = max;
    ptr->last = -1;
    return ptr;
}

void list_move_r(P_List ptr, int num)
{
    int i;
    for (i = ptr->last; i >= num; i--)
    {
        ptr->data[i + 1] = ptr->data[i];
    }
    ptr->last++;
}

bool ins_list(P_List ptr, int data)
{
    // 判断管理结构体指针是否异常
    if (ptr == NULL)
    {
        printf("管理结构体异常,插入失败...\n");
        return false;
    }
    if (ptr->last < 0)
    {
        ptr->last++;
        ptr->data[ptr->last] = data;
        return true;
    }

    // 检查当前顺序表是否已满
    if (ptr->capacity == (ptr->last + 1))
    {
        printf("当前顺序表已满...\n");
        return false;
    }

    int i;
    for (i = 0; i < ptr->last; i++)
    {
        if (data <= ptr->data[i])
        {
            list_move_r(ptr, i);

            ptr->data[i] = data;

            return true;
        }
    }

    /* 如果数据比顺序表所有数值大，直接插入到表的末尾*/
    ptr->last++;

    ptr->data[ptr->last] = data;

    return true;
}

bool display_list(P_List ptr)
{
    // 判断管理结构体指针是否异常
    if (ptr == NULL)
    {
        printf("管理结构体异常...\n");
        return false;
    }
    // 判断顺序表是否为空
    if (ptr->last < 0)
    {
        printf("当前顺序表为空...\n");
        return false;
    }
    // 遍历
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

    // 正确插入 0-6 这 7 个数字（修改循环条件）
    for (int i = 0; i < 7; i++)
    {
        ins_list(ptr, i);
    }

    // 插入数字 5
    ins_list(ptr, 3);

    display_list(ptr);

    list_destory(ptr);
    return 0;
}