#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "kernel_list.h"

// 设计一个节点
typedef struct _node
{
    // 数据域
    int data;

    // 小结构体（纯粹的前后指针）
    struct list_head p;

} node_t, *pnode_t;

pnode_t mynode_creat(int data)
{
    // 为节点申请内存空间
    pnode_t pnode = calloc(1, sizeof(node_t));

    if (pnode == NULL)
    {
        printf("为节点申请内存失败\n");

        return NULL;
    }

    // 初始化节点的指针域，指向自身
    // pnode->prev = pnode;
    // pnode->next = pnode;

    INIT_LIST_HEAD(&pnode->p);

    // 初始化节点的数据域
    pnode->data = data;

    return pnode;
}

// bool mylist_add_tail(pnode_t head, int data)
// {
//     if (head == NULL)
//     {
//         printf("头指针异常\n");

//         return false;
//     }

//     // 创建一个新的节点
//     pnode_t pnode = mynode_creat(data);

//     if (pnode == NULL)
//     {
//         printf("创建一个新的节点失败\n");

//         return false;
//     }

//     // 使用尾插法加入节点
//     list_add_tail(&pnode->p, &head->p);

//     // // 遍历找到末节点
//     // pnode_t tmp;

//     // for (tmp = head; tmp->next != head; tmp = tmp->next)
//     //     ;

//     // // 找到末节点之后，将它的指针域指向新的节点
//     // pnode->next = tmp->next;

//     // // 新节点的前驱指针要指向原末节点
//     // pnode->prev = tmp;

//     // // 原末节点的后继指针要指向新节点
//     // tmp->next = pnode;

//     // // 头结点的前驱指针要指向新的节点
//     // head->prev = pnode;

//     return true;
// }
bool list_add_head(pnode_t head, int data)
{
    if (head == NULL)
    {
        printf("头指针异常\n");

        return false;
    }

    // 创建一个新的节点
    pnode_t pnode = mynode_creat(data);

    if (pnode == NULL)
    {
        printf("创建一个新的节点失败\n");

        return false;
    }


    //使用内核链表的头插函数添加节点
    list_add(&pnode->p,&head->p);

    return true;
}


bool mylist_display(pnode_t head)
{
    if (head == NULL)
    {
        printf("头指针异常\n");

        return false;
    }

    // 遍历提取数据并打印
    // pnode_t tmp;

    // for (tmp = head->next; tmp != head; tmp = tmp->next)
    // {
    //     printf("%d ", tmp->data);
    // }

    // 定义一个小结构体的临时指针
    struct list_head *pos;

    list_for_each(pos, &head->p)
    {
        pnode_t tmp = list_entry(pos, node_t, p);
        printf("%d ", tmp->data);
    }

    printf("\n");

    return true;
}

pnode_t list_find(pnode_t head, int data)
{
    if (head == NULL)
    {
        printf("头指针异常\n");

        return NULL;
    }

    // 定义一个小结构体的临时指针
    struct list_head *pos;

    list_for_each(pos, &head->p) 
    {

        // 通过小结构体的地址返回大的结构体的地址
        pnode_t tmp = list_entry(pos, node_t, p); 

        if(tmp->data == data)
        {
            printf("找到目标节点，存储的数据为%d\n", tmp->data);

            return tmp;
        }
        
    }   

    printf("没有找到目标数据%d\n", data);

    return NULL;
}

pnode_t list_delete(pnode_t head, int data)
{
    if (head == NULL)
    {
        printf("头指针异常\n");

        return NULL;
    }

pnode_t del=list_find(head,data);

list_del_init(&del->p);
    // 定义两个临时变量
    //pnode_t tmp, del;
    // tmp = head;       // 头指针
    // del = head->next; // 首元素节点

    // // 循环遍历通过del找到需要删除的节点
    // for (; del != head && del->data != data; tmp = del, del = del->next)
    //     ;

    // if (del == head) // 遇到head
    // {
    //     printf("没有找到要删除的数据\n");

    //     return NULL;
    // }
    // else // 找到目标值
    // {
    //     // 更新指针关系
    //     tmp->next = del->next;
    // }

    return del;
}

bool list_destroy(pnode_t head)
{
    if (head == NULL)
    {
        printf("头指针异常\n");
        return false;
    }
 
    //定义小结构体的临时指针
    struct list_head *entry;
    struct list_head *tmp;

    //从第一个有效数据进行遍历
    list_for_each_safe(entry,tmp, &head->p)
    {
        //通过小的结构体地址返回大的结构体地址
        pnode_t del = list_entry(entry, node_t, p);

        //销毁节点
        if (del)
        {
            printf("当前节点即将被销毁：%d\n", del->data);
            free(del);
            del = NULL;
        }
    }

    return true;
}

int main(int argc, char **argv)
{
    // 创建头节点
    pnode_t head = mynode_creat(0);

    // 尾插法加入节点
    // int i;
    // for (i = 1; i <= 10; i++)
    // {
    //     mylist_add_tail(head, i);
    // }

    //头插法
     int i;
    for (i = 1; i <= 10; i++)
    {
        list_add_head(head, i);
    }

    // 向后遍历数据
    mylist_display(head);
    //list_find(head,6);
    list_delete(head,6);
    mylist_display(head);
    list_destroy(head);

    return 0;
}