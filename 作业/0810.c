#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct _list
{

    int size;  // 顺序栈总容量
    int top;   // 顺序栈栈顶元素下标
    int *data; // 顺序栈入口

} list_t, *plist_t;

plist_t stk_init(int size)
{
    // 申请管理结构体的内存空间
    plist_t plist = calloc(1, sizeof(struct _list));
    // 初始化管理结构体

    // 数据的入口地址
    plist->data = calloc(size, sizeof(int));

    // 设置大小以及栈顶下标
    plist->size = size;
    plist->top = -1;

    return plist;
}

bool push(plist_t plist, int data)
{
    /* 对传递的参数进行检测 */
    if (plist == NULL)
    {
        printf("管理结构体异常\n");

        return false;
    }

    /* 当前栈是否已满？ */
    if ((plist->top + 1) == plist->size)
    {
        printf("栈已满\n");
        return false;
    }

    /* 栈顶偏移量+1*/
    plist->top++;

    /* 把数据放到栈顶的位置*/
    plist->data[plist->top] = data;

    return true;
}

int pop(plist_t plist)
{
    // 判断当前的栈是否为空
    if (plist->top == -1)
    {
        printf("栈为空\n");

        return -1;
    }

    // 取出栈顶的数据

    int tmp = plist->data[plist->top];

    // 栈顶自减1
    plist->top--;

    return tmp;
}

bool list_display(plist_t plist)
{
    if (plist == NULL)
    {
        printf("管理结构体异常\n");

        return false;
    }

    /* 判断栈是否为空 */
    if (plist->top < 0)
    {
        printf("栈为空\n");
        return false;
    }

    /* 依次打印存储的元素*/
    int i;
    for (i = 0; i <= plist->top; i++)
    {

        printf("%d ", plist->data[i]);
    }
    printf("\n");

    return true;
}

bool list_destory(plist_t plist)
{
    if (plist == NULL)
    {
        printf("管理结构体异常...\n");
        return false;
    }
    /*释放数据存储空间的内存*/
    free(plist->data);
    /* 释放管理结构体的内存*/
    free(plist);
    return true;
}

void decimalToBinary(plist_t plist, int num) {
    // 从十进制数的最低位开始，逐位向上取出每一位数字
    while (num > 0) {
        // 将当前位的数字转换为二进制并压入栈中
        push(plist, num % 2);
        // 更新十进制数
        num /= 2;
    }

    // 打印二进制数
    printf("二进制数: ");
    while (!(plist->top < 0)) 
    {
        
        // 弹出栈中的元素并打印
        int top = pop(plist);
        printf("%d", top);
        
    }
}

int main(int argc, char **argv[])
{

    // 初始化顺序栈
    plist_t stk = stk_init(8);

    // 插入数据
    printf("压栈操作\n");
    for (int i = 0; i < 8; i++)
    {
        // 压栈
        printf("push:%d\n", i);
        push(stk, i);
    }
    //遍历
    printf("栈中数据:");
    list_display(stk);

    // 弹出数据
    printf("出栈操作\n");
    for (int i = 0; i < 8; i++)
    {
        // 出栈
        int data = pop(stk);
        printf("pop:%d\n", data);
    }
    
    decimalToBinary(stk,  7);
    list_destory(stk);

    return 0;
}