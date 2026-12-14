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

    // 初始化节点的指针域
    pnode->next = NULL;

    // 初始化节点的数据域
    pnode->data = data;

    return pnode;
}



bool list_Add(pnode_t head, int num)
{
    if (head == NULL)
    {
        return false;
    }

    // 创建新节点
    pnode_t new = node_creat(num);

    if (head->next == NULL) // 如果链表为空则不需查找合适的位置，直接链接即可
    {

        head->next = new;
        return true;
    }

    // 定义一个临时指针 tmp 指向头节点
    pnode_t tmp = head;

    // 找到合适的位置
    for (; tmp->next != NULL && tmp->next->data <= new->data; tmp = tmp->next)
        ;

    // 更新指针关系
    new->next = tmp->next;
    tmp->next = new;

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

int main(int argc, char **argv)
{
    // 创建头结点
    pnode_t head = node_creat(0);

    // 加入数据
    int i;
    for (i = 1; i <= 10; i++)
    {
        list_display(head,i);
    }
    
    // list_Add(head, 2);
    // list_Add(head, 9);
    // list_Add(head, 1);
    // list_Add(head, 3);
    // list_Add(head, 8);
    // list_Add(head, 6);
    // list_Add(head, 5);
    // // 遍历数据
    // list_display(head);

    return 0;
}