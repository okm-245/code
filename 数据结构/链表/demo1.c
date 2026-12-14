#include <stdio.h>
#include <stdlib.h>
typedef struct node {
    int number;
    struct node * next;
}person;
person * initLink(int n) {
    int i = 0;
    person * head = NULL, *cyclic = NULL;
    head = (person*)malloc(sizeof(person));
    head->number = 1;
    head->next = NULL;
    cyclic = head;
    for (i = 2; i <= n; i++) {
        person * body = (person*)malloc(sizeof(person));
        body->number = i;
        body->next = NULL;
        cyclic->next = body;
        cyclic = cyclic->next;
    }
    //cyclic->next = head;//首尾相连
    return head;
}

void findAndKillK(person *head, int k, int m)
{
    person *p = NULL;
    person *tail = head;
    // 找到链表最后一个结点
    while (tail->next!= NULL)
    {
        tail = tail->next;
    }
    p = head;
    // 找到编号为k的人
    while (p->number!= k)
    {
        tail = p;
        p = p->next;
    }
    // 从编号为k的人开始，当链表中只剩下一个节点时，说明所有其他节点都已出列
    while (p->next!= NULL)
    {
        int i = 0;
        // 找到从p报数1开始，报m的人，并且还要知道数m - 1的人的位置tail，方便做删除操作。
        for (i = 1; i < m; i++)
        {
            tail = p;
            p = p->next;
            if (p == NULL)
            {
                p = head;
            }
        }
        // 如果要删除的是头节点
        if (p == head)
        {
            head = head->next;
            tail->next = head;
        }
        else
        {
            // 将p从链表中删除
            tail->next = p->next;
        }
        printf("出列人的编号为:%d\n", p->number);
        // 释放p所占用的内存
        free(p);
        // p重新指向出列编号的下一个编号
        p = tail->next;
        if (p == NULL)
        {
            p = head;
        }
    }
    // 循环结束后，tail应该指向最后一个节点
    tail = p;
    if (tail == NULL)
    {
        // 如果tail为NULL，说明链表已经为空，可能是之前的处理有问题。这里简单处理，直接返回。
        return;
    }
    printf("出列人的编号为:%d\n", tail->number);
    free(tail);
}

int main() {
    int n = 0, k = 0, m = 0;
    person * head = NULL;
    printf("输入圆桌上的人数:");
    scanf("%d", &n);
    head = initLink(n);
    printf("从第几个人开始报数(k>1且k<%d)：", n);
    scanf("%d", &k);
    printf("数到几的人出列：");
    scanf("%d", &m);
    findAndKillK(head, k, m);
    return 0;
}