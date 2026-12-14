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

    // 初始化节点的指针域，指向自身
    pnode->next = pnode;

    // 初始化节点的数据域
    pnode->data = data;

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

    for (tmp = head; tmp->next != head; tmp = tmp->next)
        ;

    // 找到末节点之后，将它的指针域指向新的节点
    tmp->next = pnode;

    // 新的节点指向head
    pnode->next = head;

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

    for (tmp = head->next; tmp != head; tmp = tmp->next)
    {
        printf("%d ", tmp->data);
    }

    printf("\n");

    return true;
}

bool list_add_head(pnode_t head, int data)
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

    // 头结点的后继指针赋值给新节点的后继指针
    pnode->next = head->next;

    // 头结点的后继指针指向新节点
    head->next = pnode;

    return true;
}

bool list_add(pnode_t head, int data)
{

    if (head == NULL)
    {
        printf("头指针异常\n");

        return false;
    }

    // 创建新的节点
    pnode_t pnode = node_creat(data);

    // 判断是否为空表，若为空表，通过头结点直接指向
    if (head->next == NULL)
    {
        head->next = pnode;
        return true;
    }
    // 定义一个临时变量
    pnode_t tmp;

    // 遍历及判断数据
    for (tmp = head; tmp->next != head && tmp->next->data <= data; tmp = tmp->next)
        ;

    // 找到合适的位置，就更改指针的关系
    pnode->next = tmp->next;

    tmp->next = pnode;

    return true;
}

pnode_t list_delete(pnode_t head, int data)
{
    if (head == NULL)
    {
        printf("头指针异常\n");

        return NULL;
    }

    // 定义两个临时变量
    pnode_t tmp, del;
    tmp = head;       // 头指针
    del = head->next; // 首元素节点

    // 循环遍历通过del找到需要删除的节点
    for (; del != head && del->data != data; tmp = del, del = del->next)
        ;

    if (del == head) // 遇到head
    {
        printf("没有找到要删除的数据\n");

        return NULL;
    }
    else // 找到目标值
    {
        // 更新指针关系
        tmp->next = del->next;
    }

    return del;
}

bool list_destroy(pnode_t head)
{
    pnode_t tmp = head->next; // 第一个数据节点

    if (head == NULL)
    {
        printf("头指针异常\n");

        return false;
    }
    pnode_t next;

    while (tmp != head)
    {
        // 保存数据节点的指针域
        next = tmp->next;

        printf("释放数据域为%d的节点\n", tmp->data);

        // 释放数据节点占用的内存
        free(tmp);

        // 指向下一个节点
        tmp = next;
    }

    return true;
}

pnode_t list_find(pnode_t head, int data)
{
    if (head == NULL)
    {
        printf("头指针异常\n");

        return NULL;
    }

    // 定义临时变量
    pnode_t pnode;
    pnode = head->next; // 首元素节点

    // 循环遍历通过pnode找到目标节点
    for (; pnode != head && pnode->data != data; pnode = pnode->next)
        ;

    if (pnode == head) // 遇到head
    {
        printf("没有找到目标数据%d\n", data);

        return NULL;
    }

    printf("找到目标节点，存储的数据为%d\n", pnode->data);

    return pnode;
}

int main(int argc, char **argv)
{
    // 创建头结点
    pnode_t head = node_creat(0);

#if 1
    // 尾插法加入数据
    int i;
    for (i = 1; i <= 10; i++)
    {
        list_add_tail(head, i);
    }

#else
    // 头插法加入数据
    int i;
    for (i = 1; i <= 10; i++)
    {
        list_add_head(head, i);
    }

#endif
    // 遍历数据
    list_display(head);

    list_add(head, 5);

    // 遍历数据
    list_display(head);

    pnode_t del = list_delete(head, 4);
    free(del);
    del = NULL;

    // 遍历数据
    list_display(head);

    list_find(head, 9);

    list_destroy(head);

    free(head);
    head = NULL;

    return 0;
}