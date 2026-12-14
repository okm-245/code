/*使用链表实现队列*/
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

bool queue_entry(pnode_t head, int data)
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

    return true;
}

pnode_t queue_out(pnode_t head)
{
    if (head->next == NULL)
    {
        printf("当前队列为空\n");

        return NULL;
    }

    // 首数据节点素删除

    // 临时指针指向首数据节点
    pnode_t tmp = head->next;

    // 首数据节点的指针域赋值给头结点的指针域
    head->next = tmp->next;

    return tmp;
}

//取出队头的数据
pnode_t queue_front(pnode_t head)
{
    if (head->next == NULL)
    {
        printf("当前队列为空\n");

        return NULL;
    }

    return head->next;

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

    while (tmp != NULL)
    {
        // 保存数据节点的指针域
        next = tmp->next;

        // 释放数据节点占用的内存
        free(tmp);

        // 指向下一个节点
        tmp = next;
    }

    return true;
}

int main(int argc, char **argv)
{
    //创建头结点
    pnode_t head=node_creat(0);

    //入队，实际上使用的就是尾插法
    int i;
    for(i=1; i<=10; i++)
    {
        queue_entry(head,i);

    }

    // 查询队头的数据
    pnode_t tmp=queue_front(head);
    printf("查询队头的数据:%d\n",tmp->data);

    // 出队，若所有数据出队完毕,头结点的指针域是NULL
    while(head->next) 
    {
        tmp=queue_out(head);

        if(tmp)
        {
            printf("出队:%d\n",tmp->data);
            free(tmp);
        }
    }
    
    tmp=NULL;


    //释放头结点内存空间
    free(head);
    head=NULL;
    
    return 0;
}