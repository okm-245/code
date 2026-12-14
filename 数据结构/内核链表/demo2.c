#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "Kernel_List.h" //用双引号标识头文件，就是优先搜索工程目录下头文件

/* 构建学生的结构体 */
struct student
{
    char name[20];
    unsigned int age;
};


/* 节点设计 */
typedef struct node
{
    // 数据域
    struct student stu;

    // 内核链表的结构体
    struct list_head p;

} Node, *P_Node;

/* 创建新的节点 */
P_Node NewNode_Init(struct student stu)
{
    /*定义一个结构体类型的指针*/
    P_Node new = calloc(1, sizeof(Node));

    /*判断指针是否合法*/
    if (new == NULL)
    {
        return NULL;
    }

    //使用内核链表提供的函数，初始化链表头
    INIT_LIST_HEAD(&new->p);

    // 初始化数据域

    //复制名字信息
    strcpy(new->stu.name,stu.name);

    //赋值学生的年龄
    new->stu.age=stu.age;

    return new;
}

/*尾插法*/
int List_Add_Tail(P_Node head, struct student stu)
{
    /*判断指针是否合法*/
    if (head == NULL)
    {
        printf("链表异常...\n");
        return -1;
    }

    //创建新的节点
    P_Node new =NewNode_Init(stu);

    if (new == NULL)
    {
        printf("创建新节点异常...\n");
        return -1;
    }   

    //使用尾插法插入节点
    list_add_tail(&new->p,&head->p);

    return 0;
}



int Display_List(P_Node head)
{
    /*判断指针是否合法*/
    if (head == NULL)
    {
        printf("链表异常...\n");
        return -1;
    }

    //定义一个小结构体的临时指针
    struct list_head *pos;


    //从第一个有效数据进行遍历
    list_for_each(pos,&head->p)
    {

        //通过小的结构体地址返回大的结构体地址
        P_Node tmp=list_entry(pos,Node,p);

        printf("%s %d ",tmp->stu.name,tmp->stu.age);
    }

    printf("\n");

   
}



bool Destroy_List(P_Node head)
{
    if (head == NULL)
    {
        printf("链表头异常...\n");
        return false;
    }

    //定义小结构体的临时指针
    struct list_head *entry;
    struct list_head *tmp;

    //从第一个有效数据进行遍历
    list_for_each_safe(entry,tmp, &head->p)
    {
        //通过小的结构体地址返回大的结构体地址
        P_Node del = list_entry(entry, Node, p);

        //销毁节点
        if (del)
        {
            printf("当前节点即将被销毁：%s %d\n", del->stu.name,del->stu.age);
            //list_del(&del->p);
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
    P_Node head = NewNode_Init(stu_head);

    // 尾插法，添加10个节点
    int i;

    // 尾插法
    List_Add_Tail(head, stu_jack);
    List_Add_Tail(head, stu_bill);
    List_Add_Tail(head, stu_rose);


    //遍历
    printf("遍历节点:\n");
    Display_List(head);

   
    //销毁链表
    Destroy_List(head); 

    return 0;
}