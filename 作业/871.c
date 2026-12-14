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

    // 初始化节点的数据域
    pnode->data = data;
    pnode->next = NULL; // 初始化为 NULL，后面再正确设置

    return pnode;
}

bool list_add_tail(pnode_t head, int data)
{
    if (head == NULL)
    {
        printf("头指针异常\n");

        return false;
    }

    // 创建一个新的节点
    pnode_t pnode = node_creat(data);

    if (pnode == NULL)
    {
        printf("创建一个新的节点失败\n");

        return false;
    }

    // 遍历找到末节点
    pnode_t tmp;

    for (tmp = head; tmp->next!= NULL; tmp = tmp->next)
        ;

    // 找到末节点之后，将它的指针域指向新的节点
    tmp->next = pnode;

    // 新的节点指向 NULL（因为这是单向链表，不是循环链表了）
    pnode->next = NULL;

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

    for (tmp = head; tmp!= NULL; tmp = tmp->next)
    {
        printf("%d ", tmp->data);
    }

    printf("\n");

    return true;
}

// 递归函数用于释放链表节点内存
void list_destroy_recursive(pnode_t pnode)
{
    if (pnode == NULL)
    {
        return;
    }
    // 先递归处理下一个节点
    list_destroy_recursive(pnode->next);
     printf("释放数据域为%d的节点\n", pnode->data);
    // 然后再释放当前节点
    free(pnode);
}

// 辅助函数，用于调用递归函数并开始销毁链表
void list_destroy(pnode_t head)
{
    if (head == NULL)
    {
        printf("头指针异常\n");
        return;
    }
    // 将头节点的下一个节点传递给 list_destroy_recursive
    list_destroy_recursive(head->next);
    printf("释放数据域为%d的节点\n", head->data);
    // 释放头节点内存
    free(head);
}

int main(int argc, char **argv)
{
    // 创建头结点
    pnode_t head = node_creat(0);

    // 尾插法加入数据
    int i;
    for (i = 1; i <= 10; i++)
    {
        list_add_tail(head, i);
    }

    // 遍历数据
    list_display(head);

    list_destroy(head);

    return 0;
}