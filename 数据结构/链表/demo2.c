#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

// 设计一个节点
typedef struct _node
{
    // 数据域
    int data;

    // 指针域
    struct _node *prev;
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
    pnode->prev = pnode;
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
    // 尾插法
    pnode_t tmp;

    for (tmp = head; tmp->next != head; tmp = tmp->next)
        ;

    // 新的节点指向head
    pnode->next = tmp->next;

    // 新的节点前驱指针指向原末尾节点
    pnode->prev = tmp;

    // 找到末节点之后，将它的指针域指向新的节点
    tmp->next = pnode;

    head->prev = pnode;

    // 头插法
    //  pnode_t tmp=head->next;

    // head->next=pnode;

    // pnode->next = tmp;

    // pnode->prev=head;

    return true;
}



pnode_t list_find(pnode_t head, int num)
{
    if (head == NULL || head->next == head)
    {
        printf("链表头异常...\n");
        return NULL;
    }

    // 指向第一个有效的节点
    pnode_t tmp;

    // 遍历去查找对应的节点
    for (tmp = head->next; tmp != head; tmp = tmp->next)
    {
        if (tmp->data == num)
        {
            printf("找到数据 %d\n", num);
            return tmp;
        }
    }
    return NULL;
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

    // for (tmp = head->next; tmp != head; tmp = tmp->next)
    // {
    //     printf("%d ", tmp->data);
    // }

    // printf("\n");

    // return true;
    // 向后遍历

    // 从第一个有效数据进行遍历
    for (tmp = head->next; tmp != head; tmp = tmp->next)
    {
        printf("%d ", tmp->data);
    }

    // 向前遍历

    // 从最后一个有效数据进行遍历
    //  for(tmp=head->prev; tmp!=head; tmp=tmp->prev)
    //  {
    //      printf("%d ",tmp->data);
    //  }

    printf("\n");

    return 0;
}

int main(int argc, char **argv)
{
    // 创建头结点
    pnode_t head = node_creat(0);

    // 尾插法加入数据
    // int i;
    // for (i = 1; i <= 10; i++)
    // {
    //     list_add_tail(head, i);
    // }
    list_add_tail(head, 7);
    list_add_tail(head, 3);
    list_add_tail(head, 7);
    list_add_tail(head, 4);
    list_add_tail(head, 3);
    list_add_tail(head, 2);
    list_add_tail(head, 1);
    


    // 遍历显示数据
    list_display(head);

    list_find(head, 2);

    return 0;
}