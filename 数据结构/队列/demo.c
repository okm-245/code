/*使用顺序表实现队列*/
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct _list
{

    int capacity; // 循环队列总容量
    int front;    // 循环队列队头下标
    int rear;     // 循环队列队尾下标
    int *data;    // 循环队列入口

} list_t, *plist_t;

plist_t list_init(int max)
{
    /* 定义一个管理结构体类型的指针变量，为它分配内存空间*/
    plist_t plist = calloc(1, sizeof(list_t));

    if (plist == NULL)
    {
        printf("管理结构体申请内存空间失败\n");

        return NULL;
    }

    /* 分配数据存储空间*/
    plist->data = calloc(max, sizeof(int));

    if (plist->data == NULL)
    {
        printf("分配数据存储空间失败\n");

        return NULL;
    }

    /*设置管理结构体的初始化信息*/
    plist->capacity = max; // 容量为max
    plist->front = 0;      // 队头下标为0
    plist->rear = 0;       // 队尾下标为0

    return plist;
}

bool queue_entry(plist_t q, int data)
{

    // 判断队列是否已满，如果已满的话，不能入队
    if ((q->rear + 1) % q->capacity == q->front)
    {
        printf("当前队列已满,数据%d不能入队\n", data);
        return false;
    }

    // 把数据丢到队尾下标的位置
    q->data[q->rear] = data;

    // 队尾下标+1，避免使用q->rear++出现越界问题
    q->rear = (q->rear + 1) % q->capacity;

    return true;
}

int queue_out(plist_t q)
{
    // 判断队列是否为空，若为空是不能出队
    if (q->rear == q->front)
    {
        printf("当前队列为空\n");
        return -1;
    }

    // 提取队头的数据
    int tmp = q->data[q->front];

    // 队头下标+1，避免使用q->front++出现越界问题
    q->front = (q->front + 1) % q->capacity;

    return tmp;
}

int queue_length(plist_t q)
{
    if (q->rear == q->front)
    {
        return 0;
    }

    return (q->rear - q->front);
}

int queue_front(plist_t q)
{
    // 判断队列是否为空，若为空是不能出队
    if (q->rear == q->front)
    {
        printf("当前队列为空\n");
        return -1;
    }

    // 提取队头的数据
    return q->data[q->front];
}

void list_destroy(plist_t q)
{
    if (q == NULL)
    {
        printf("队列为空，无法销毁\n");
        return;
    }

    // 释放数据存储空间
    free(q->data);

    // 释放队列管理结构体
    free(q);
}

int main(int argc, char **argv)
{
    // 初始化队列
    plist_t q = list_init(10);

    // 入队，队列已满，不允许添加数据
    int i;
    for (i = 1; i <= 10; i++)
    {
        queue_entry(q, i);
    }

    // 查询队列的长度
    printf("queue length=%d\n", queue_length(q));

    // 出队
    for (i = 0; i < 10; i++)
    {
        int data = queue_out(q);
        if (data == -1)
            break;

        printf("出队:%d\n", data);
    }
    printf("\n");
    list_destroy(q);

    return 0;
}