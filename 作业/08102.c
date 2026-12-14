#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 学生信息 */
struct student {
    char name[20];
    unsigned int age;
};

/* 队列节点 */
typedef struct node {
    struct student stu;
    struct node *next;
} Node;

/* 队列 */
typedef struct {
    Node *front;
    Node *rear;
} Queue;

/* 创建队列 */
Queue* createQueue() {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    if (q == NULL) {
        printf("内存分配失败\n");
        return NULL;
    }
    q->front = q->rear = NULL;
    return q;
}

/* 入队 */
void enqueue(Queue *q, struct student stu) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("内存分配失败\n");
        return;
    }
    newNode->stu = stu;
    newNode->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = newNode;
        return;
    }

    q->rear->next = newNode;
    q->rear = newNode;
}

/* 出队 */
struct student dequeue(Queue *q) {
    if (q->front == NULL) {
        printf("队列为空\n");
        return (struct student){"", 0};
    }

    Node *temp = q->front;
    struct student stu = temp->stu;
    q->front = q->front->next;

    if (q->front == NULL) {
        q->rear = NULL;
    }

    free(temp);
    return stu;
}

/* 显示队列 */
void displayQueue(Queue *q) {
    Node *temp = q->front;
    while (temp != NULL) {
        printf("%s %d\n", temp->stu.name, temp->stu.age);
        temp = temp->next;
    }
}

/* 销毁队列 */
void destroyQueue(Queue *q) {
    Node *temp;
    while (q->front != NULL) {
        temp = q->front;
        q->front = q->front->next;
        free(temp);
    }
    q->rear = NULL;
}

int main() 
{
    Queue *q = createQueue();

    struct student stu_jack = {"jack", 21};
    struct student stu_bill = {"bill", 23};
    struct student stu_rose = {"rose", 18};

    enqueue(q, stu_jack);
    enqueue(q, stu_bill);
    enqueue(q, stu_rose);

    printf("队列中的学生信息：\n");
    displayQueue(q);

    destroyQueue(q);

    return 0;
}