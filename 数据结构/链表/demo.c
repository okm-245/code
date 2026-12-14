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

    for (tmp = head; tmp->next != NULL; tmp = tmp->next)
        ;

    // 找到末节点之后，将它的指针域指向新的节点
    tmp->next = pnode;

    return data;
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

    for (tmp = head->next; tmp!= NULL; tmp = tmp->next)
    {
        printf("%d ",tmp->data);

    }

    printf("\n");

    return true;
        
}



pnode_t list_delete(pnode_t head, int data)
{
    if (head == NULL)
    {
        printf("头指针异常\n");

        return false;
    }

    // 定义两个临时变量
    pnode_t tmp, del;
    tmp = head;       // 头指针
    del = head->next; // 首元素节点

    // 循环遍历通过del找到需要删除的节点
    for (; del != NULL && del->data != data; tmp = del, del = del->next)
        ;

    if (del == NULL) // 遇到NULL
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

int main(int argc, char **argv)
{
    //创建头结点
    pnode_t head=node_creat(0);

    //尾差法加入数据
    int i;
    for(i=1; i<=10; i++)
    {
        list_add_tail(head,i);

    }

    //遍历数据
    list_display(head);
    list_delete(head,5);
    list_display(head);

    return 0;
}