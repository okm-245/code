#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getch.h>

/* 学生信息 */
struct student
{
    char name[20];    // 姓名
    unsigned int age; // 年龄
    char sex;         // 性别
    unsigned int sno; // 学号
    float score;      // 成绩
} stu_t;

/* 队列节点 */
typedef struct node
{
    struct student stu;
    struct node *next;
} Node;

/* 队列 */
typedef struct
{
    Node *front;
    Node *rear;
    int student_count; // 存储总人数
    float total_score; // 用于存储总成绩

} Queue;

/* 创建队列 */
Queue *createQueue()
{
    Queue *q = (Queue *)malloc(sizeof(Queue));
    if (q == NULL)
    {
        printf("内存分配失败\n");
        return NULL;
    }
    q->front = q->rear = NULL;
    return q;
}

/* 入队 */
void enqueue(Queue *q, struct student stu)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode == NULL)
    {
        printf("内存分配失败\n");
        return;
    }
    newNode->stu = stu;
    newNode->next = NULL;

    if (q->rear == NULL)
    {
        q->front = q->rear = newNode;
    }
    else
    {
        q->rear->next = newNode;
        q->rear = newNode;
    }
    q->student_count++;                   // 更新人数
    q->total_score += newNode->stu.score; // 更新总成绩
}

// 获取学生数量
int getstudent_count(Queue *q)
{
    return q->student_count;
}

/*计算平均成绩*/
float calculate_average_score(Queue *q)
{
    if (q->student_count == 0)
        return 0; // 避免除以零
    return q->total_score / q->student_count;
}

/* 出队 */
struct student dequeue(Queue *q)
{
    if (q->front == NULL)
    {
        printf("队列为空\n");
        return (struct student){"", 0};
    }

    Node *temp = q->front;
    struct student stu = temp->stu;
    q->front = q->front->next;

    if (q->front == NULL)
    {
        q->rear = NULL;
    }

    free(temp);
    return stu;
}

/* 遍历队列 */
void displayQueue(Queue *q)
{
    Node *temp = q->front;
    while (temp != NULL)
    {
        printf("姓名:%s,年龄:%d,性别:%c,学号:%u,成绩:%.2f\n", temp->stu.name, temp->stu.age, temp->stu.sex, temp->stu.sno, temp->stu.score);
        temp = temp->next;
    }
}

/* 销毁队列 */
void destroyQueue(Queue *q)
{
    Node *temp;
    while (q->front != NULL)
    {
        temp = q->front;
        q->front = q->front->next;
        free(temp);
    }
    q->rear = NULL;
}

/*主界面*/
void print_menu(Queue *q)
{
    printf("1.添加学生\n");
    printf("2.打印所有学生信息\n");
    printf("3.按学号排序并打印学生信息\n");
    printf("4.按年龄排序并打印学生信息\n");
    printf("5.按成绩排序并打印学生信息\n");
    printf("6.统计学生人数\n");
    printf("7.计算学生平均成绩\n");
    printf("8.导出学生信息\n");
    printf("9.退出系统\n");
}

/* 按学号排序并打印学生信息 */
void sort_display_sno(Queue *q)
{
    if (q->front == NULL)
        return;

    Node *current = q->front;

    while (current != NULL)
    {
        Node *min = current;
        Node *temp = current->next;

        while (temp != NULL)
        {
            if (temp->stu.sno < min->stu.sno)
            {
                min = temp;
            }
            temp = temp->next;
        }

        if (min != current)
        {
            struct student temp_stu = current->stu;
            current->stu = min->stu;
            min->stu = temp_stu;
        }

        current = current->next;
    }

    // 打印排序后的队列
    current = q->front;
    while (current != NULL)
    {
        printf("姓名:%s 年龄:%d 性别:%c 学号:%u 成绩:%.2f\n", current->stu.name, current->stu.age, current->stu.sex, current->stu.sno, current->stu.score);
        current = current->next;
    }
}

/* 按年龄排序并打印学生信息 */
void sort_display_age(Queue *q)
{
    if (q->front == NULL)
        return;

    Node *current = q->front;

    while (current != NULL)
    {
        Node *min = current;
        Node *temp = current->next;

        while (temp != NULL)
        {
            if (temp->stu.age < min->stu.age)
            {
                min = temp;
            }
            temp = temp->next;
        }

        if (min != current)
        {
            struct student temp_stu = current->stu;
            current->stu = min->stu;
            min->stu = temp_stu;
        }

        current = current->next;
    }

    // 打印排序后的队列
    current = q->front;
    while (current != NULL)
    {
        printf("姓名:%s 年龄:%d 性别:%c 学号:%u 成绩:%.2f\n", current->stu.name, current->stu.age, current->stu.sex, current->stu.sno, current->stu.score);
        current = current->next;
    }
}

/* 按成绩排序并打印学生信息 */
void sort_display_score(Queue *q)
{
    if (q->front == NULL)
        return;

    Node *current = q->front;

    while (current != NULL)
    {
        Node *min = current;
        Node *temp = current->next;

        while (temp != NULL)
        {
            if (temp->stu.score < min->stu.score)
            {
                min = temp;
            }
            temp = temp->next;
        }

        if (min != current)
        {
            struct student temp_stu = current->stu;
            current->stu = min->stu;
            min->stu = temp_stu;
        }

        current = current->next;
    }

    // 打印排序后的队列
    current = q->front;
    while (current != NULL)
    {
        printf("姓名:%s 年龄:%d 性别:%c 学号:%u 成绩:%.2f\n", current->stu.name, current->stu.age, current->stu.sex, current->stu.sno, current->stu.score);
        current = current->next;
    }
}

//导出信息
void export_students_to_file(Queue *q, const char *filename) 
{
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("无法打开文件\n");
        return;
    }

    Node *current = q->front;
    while (current != NULL) {
        fprintf(file, "姓名:%s 年龄:%d 性别:%c 学号:%u 成绩:%.2f\n", 
                current->stu.name, current->stu.age, current->stu.sex, current->stu.sno, current->stu.score);
        current = current->next;
    }

    fclose(file);
}

//主函数
int main()
{
    Queue *q = createQueue();
    print_menu(q);

    // 处理用户输入
    int choice;
    do
    {
        printf("请输入你的操作(1-9): ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            // 添加学生
            struct student stu;
            printf("请输入学生姓名: ");
            scanf("%s", stu.name);
            printf("请输入学生年龄: ");
            scanf("%d", &stu.age);
            printf("请输入学生性别: ");
            scanf(" %c", &stu.sex); // 注意前面的空格，用于跳过缓冲区中的换行符
            printf("请输入学生学号: ");
            scanf("%d", &stu.sno);
            printf("请输入学生成绩: ");
            scanf("%f", &stu.score);
            enqueue(q, stu);
            printf("学生已添加。\n");
            break;
        case 2:
            // 打印所有学生信息

            printf("学生信息如下:\n");
            displayQueue(q);
            break;
        case 3:
            // 按学号排序并打印学生信息
            printf("按学号排序:\n");
            sort_display_sno(q);
            break;
        case 4:
            // 按年龄排序并打印学生信息
            printf("按年龄排序:\n");
            sort_display_age(q);
            break;
        case 5:
            // 按成绩排序并打印学生信息
            printf("按成绩排序:\n");
            sort_display_score(q);
            break;
        case 6:
            // 统计学生人数
            printf("人数:%d\n", getstudent_count(q));
            break;
        case 7:
            // 计算学生平均成绩
            printf("平均成绩: %.2f\n", calculate_average_score(q));
            break;
        case 8:
            // 导出学生信息
            export_students_to_file(q, "students.txt");
            break;
        case 9:
            // 退出系统
            destroyQueue(q);
            printf("退出系统。\n");
            break;
        default:
            printf("无效的选项，请重新输入。\n");
        }
    } while (choice != 9);

    destroyQueue(q);
    // 删除文件
    //remove("students.txt");

    return 0;
}