#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "kernel_list.h"


/* 学生信息 */
struct student
{
    char name[20];
    unsigned int age;
};
// 设计一个节点
typedef struct _node
{
    // 数据域
    struct student stu;

    // 小结构体（纯粹的前后指针）
    struct list_head p;

} node_t, *pnode_t;

pnode_t node_creat(struct student stu)
{
  
    // 为节点申请内存空间
    pnode_t pnode = calloc(1, sizeof(node_t));

    if (pnode == NULL)
    {
        printf("为节点申请内存失败\n");

        return NULL;
    }

    
//使用内核链表提供的函数，初始化链表头
    INIT_LIST_HEAD(&pnode->p);

    // 初始化节点的数据域
  strcpy(pnode->stu.name,stu.name);

  pnode->stu.age=stu.age;

    return pnode;
}

bool mylist_add_tail(pnode_t head, struct student stu)
{
    if (head == NULL)
    {
        printf("头指针异常\n");

        return false;
    }

    // 创建一个新的节点
    pnode_t pnode = node_creat(stu);

    if (pnode == NULL)
    {
        printf("创建一个新的节点失败\n");

        return false;
    }


    //使用内核链表的头插函数添加节点
    list_add_tail(&pnode->p,&head->p);

    return true;
}


bool mylist_display(pnode_t head)
{
    if (head == NULL)
    {
        printf("头指针异常\n");

        return false;
    }

    
    // 定义一个小结构体的临时指针
    struct list_head *pos;

    list_for_each(pos, &head->p)
    {
        pnode_t tmp = list_entry(pos, node_t, p);
        printf("%s %d ", tmp->stu.name,tmp->stu.age);
    }

    printf("\n");

    return true;
}

pnode_t list_find(pnode_t head, struct student stu)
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

        // 使用strcmp比较字符串内容
        if(strcmp(tmp->stu.name, stu.name) == 0)
        {
            printf("找到目标节点,存储的数据为学生name:%s age:%d\n", tmp->stu.name,tmp->stu.age);
            return tmp;
        }
    }   

    printf("没有找到目标数据%s\n", stu.name);
    return NULL;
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
            printf("当前节点即将被销毁：%s %d\n", del->stu.name,del->stu.age);
            free(del);
            del = NULL;
        }
    }

    return true;
}

int main(int argc, char **argv)
{
    struct student stu_head={"head",0};
    struct student stu_jack={"jack",21};
    struct student stu_bill={"bill",23};
    struct student stu_rose={"rose",18}; 
    // 创建头节点
    pnode_t head = node_creat(stu_head);

    // 尾插法加入节点
    int i;
    mylist_add_tail(head, stu_jack);
    mylist_add_tail(head, stu_bill);
    mylist_add_tail(head, stu_rose);

    
    // 向后遍历数据
    mylist_display(head);
   list_find(head,stu_bill);
   
    list_destroy(head);

    return 0;
}