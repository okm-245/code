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
    pnode_t tmp;

    for (tmp = head; tmp->next!= head; tmp = tmp->next)
        ;

    // 新的节点指向head
    pnode->next = tmp->next;

    // 新的节点前驱指针指向原末尾节点
    pnode->prev = tmp;

    // 找到末节点之后，将它的指针域指向新的节点
    tmp->next = pnode;

    head->prev = pnode;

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
    for (tmp = head; tmp->next!= head && tmp->next->data <= data; tmp = tmp->next)
        ;

    // 找到合适的位置，就更改指针的关系
    // 前一个节点的后继指针域赋值给新节点的后继指针域
    pnode->next = tmp->next;   // 这里应该是 pnode->next = tmp->next;
    // 新节点的前驱指针域指向前一个节点
    pnode->prev = tmp;         // 这里应该是 pnode->prev = tmp;
    // 前一个节点后继指针域指向新的节点
    tmp->next = pnode;
    // 后一个节点前驱指针要指向新的节点
    if (pnode->next!= NULL)   // 这里应该是 pnode->next!= NULL
    {
        pnode->next->prev = pnode;
    }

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
    for (tmp = head->next; tmp!= head; tmp = tmp->next)
    {
        if (tmp->data == num)
        {
            printf("找到数据 %d\n", num);
            return tmp;
        }
    }
    return NULL;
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
    for (; del!= head && del->data!= data; tmp = del, del = del->next)
    {
        // 循环体可以为空，这里可以根据需要添加一些其他操作，比如在循环中打印一些信息等
    }

    if (del == head) // 遇到head
    {
        printf("没有找到要删除的数据\n");
        return NULL;
    }
    else // 找到目标值
    {
        // 更新指针关系
        del->prev->next = del->next;
        del->next->prev = del->prev;
    }

    return del;
}

// 移动节点函数，实现将节点从当前位置移动到目标位置之后（假设目标位置在当前节点之后）
bool list_move(pnode_t head, int move_num, int dest_num)
{
    if (head == NULL || head->next == head)
    {
        printf("链表异常,或链表为空 ....\n");
        return false;
    }
    // 在链表中查找目标节点的位置
    pnode_t dest = list_find(head, dest_num);
    // 在链表中查找原目标的位置
    pnode_t move_t = list_find(head, move_num);

    if (dest == NULL)
    {
        printf("没有找到目标位置的节点 ....\n");
        return false;
    }

    // 先删除要移动的节点
    pnode_t move = list_delete(head, move_num);

    if (move == NULL)
    {
        printf("没有找到移动的节点 ....\n");
        return false;
    }

    // 修改指针
    dest->next->prev = move;
    move->next = dest->next;
    dest->next = move;
    move->prev = dest;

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

    // 向后遍历

    // 从第一个有效数据进行遍历
    for (tmp = head->next; tmp!= head; tmp = tmp->next)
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

    return true;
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

    // 遍历显示数据
    list_display(head);

    // 假设移动节点 3 到节点 6 之后
    list_move(head, 3, 6);

    // 再次遍历显示数据
    list_display(head);

    return 0;
}