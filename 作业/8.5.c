#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 定义顺序表结构体
typedef struct list
{
    int *data;
    int capacity;
    int size;
} List;

// 初始化顺序表
List *list_init(int max)
{
    List *ptr = (List *)malloc(sizeof(List));
    ptr->data = (int *)malloc(max * sizeof(int));
    ptr->capacity = max;
    ptr->size = 0;
    return ptr;
}

// 释放顺序表内存
void list_destory(List *ptr)
{
    free(ptr->data);
    free(ptr);
}

// 插入正整数到顺序表中合适位置，保持从小到大顺序
void insert_sorted(List *ptr, int data)
{
    if (ptr->size == ptr->capacity)
    {
        printf("顺序表已满，无法插入新数据。\n");
        return;
    }
    int i = ptr->size;
    while (i > 0 && ptr->data[i - 1] > data)
    {
        ptr->data[i] = ptr->data[i - 1];
        i--;
    }
    ptr->data[i] = data;
    ptr->size++;
}

// 删除指定值（这里是负整数的绝对值），改进以处理多个相同值的情况
bool delete_value(List *ptr, int value)
{
    int i, j;
    bool found = false;
    for (i = 0; i < ptr->size; i++)
    {
        if (ptr->data[i] == value)
        {
            found = true;
            // 将后面的元素向前移动覆盖当前要删除的值
            for (j = i; j < ptr->size - 1; j++)
            {
                ptr->data[j] = ptr->data[j + 1];
            }
            ptr->size--;
            // 由于后面的元素可能还有相同的值，所以不立即返回，继续查找
            i--; 
        }
    }
    return found;
}

// 打印顺序表内容
void display_list(List *ptr)
{
    if (ptr->size == 0)
    {
        printf("当前顺序表为空。\n");
        return;
    }
    for (int i = 0; i < ptr->size; i++)
    {
        printf("%d ", ptr->data[i]);
    }
    printf("\n");
}

int main()
{
    List *ptr = list_init(10); // 初始化一个容量为 10 的顺序表
    int input;
    printf("请输入数字（正整数将按顺序插入，负整数将删除其绝对值数据，输入 0 结束程序）：\n");
    while (true)
    {
        scanf("%d", &input);
        if (input == 0)
        {
            break;
        }
        else if (input > 0)
        {
            insert_sorted(ptr, input);
        }
        else
        {
            int value_to_delete = abs(input);
            if (delete_value(ptr, value_to_delete))
            {
                printf("成功删除 %d。\n", value_to_delete);
            }
            else
            {
                printf("%d 不在顺序表中，无法删除。\n", value_to_delete);
            }
        }
        display_list(ptr);
    }
    list_destory(ptr);
    return 0;
}