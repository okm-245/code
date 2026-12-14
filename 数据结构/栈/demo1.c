#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

// 设计一个节点
typedef struct _node
{
    // 数据域
    int data;
    // 指针域
    struct _node *next;
} node_t, *pnode_t;

pnode_t node_creat(int data)
{
    // 为节点申请内存空间
    pnode_t pnode = calloc(1, sizeof(node_t));
    if (pnode == NULL)
    {
        printf("为节点申请内存失败\n");
        return NULL;
    }

    // 初始化节点指针域
    pnode->next = NULL;

    // 初始化节点指针域
    pnode->data = data;

    return pnode;
}

bool push(pnode_t head, int data)
{
    if (head== NULL)
    {
        printf("创建一个新的节点失败\n");

        return false;
    }

    //创建一个新节点
    pnode_t pnode =node_creat(data);
    if(pnode==NULL)
    {
        printf("创建一个新的节点失败\n");

        return false;
    }

    // 头节点的后继指针赋值给新节点的后继指针

    pnode->next = head->next;

    // 头节点的后继指针指向新节点

    head->next = pnode;

    return true;
}

bool list_display(pnode_t head)
{
    if (head == NULL)
    {
        printf("头指针异常\n");

        return false;
    }

    // 遍历提取数据并打印
    pnode_t tmp;

    for (tmp = head->next; tmp != NULL; tmp = tmp->next)
    {
        printf("%d ", tmp->data);
    }
    printf("\n");
    return true;
}

pnode_t pop(pnode_t head)
{
    if (head == NULL)
    {
        printf("头指针异常\n");

        return false;
    }

    // 找到首数据节点
    pnode_t tmp = head->next;

    // 将待出栈的节点指针域复制给头节点的指针域
    head->next = tmp->next;

    // 将待出栈的节点指针域赋值为NULL

    tmp->next = NULL;

    return tmp;
}

int main(int argc, char **argv)
{
    // 创建头节点
    pnode_t head = node_creat(0);

    // 压栈
    int i;
    printf("压栈:1 2 3 4 5 6 7 8 9 10\n");
    for (i = 1; i <= 10; i++)
    {
        push(head, i);
    }

    // 遍历
    printf("遍历:");
    list_display(head);

    // 出栈
    printf("出栈：\n");
    for (i = 0; i < 10; i++)
    {
        pnode_t tmp = pop(head);
        if (tmp)
        {
            printf("pop:%d\n", tmp->data);
            free(tmp);
        }
    }

    // 销毁节点
    free(head);
    head = NULL;
    return 0;
}