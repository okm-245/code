#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct _list
{
    int capaciity; // 顺序表元素总量
    int last;      // 最末元素下标
    int *data;     // 顺序表存储的空间元素类型为int

} list_t, *plist_t;

plist_t list_init(int max)
{
    /*定义一个管理结构体类型的指针变量，为他分配内存空间*/
    plist_t plist = calloc(1, sizeof(list_t));

    if (plist == NULL)
    {
        printf("管理结构体分配失败\n");
        return NULL;
    }
    /*分配数据存储空间*/
    plist->data = calloc(max, sizeof(int));
    if (plist->data == NULL)
    {
        printf("分配数据存储空间失败\n");
        return plist:
    }
}

bool list_insert(plist_t plist, int data)
{
    /*对传递的参数进行检测*/
    if (plist == NULL)
    {
        printf("管理结构体异常\n");
        return false;
    }

    /*检测顺序表是否已满*/
    if (plist->last + 1 == plist->capaciity)
    {
        printf("顺序表已满\n");

        return false;
    }

    /*插入数据*/
    plist->last++;
    *(plist->data + plist->last) = data;
    return true;
}

bool list_display(plist_t plist)
{
    if (plist == NULL)
    {
        printf("管理结构体异常\n");
        return false;
    }

    /*判断是否为空表*/
    if (plist->last < 0)
    {
        printf("表为空\n");
        return false;
    }

    /*依次打印存储元素*/
    int i;
    for (i = 0; i <= plist->last; i++)
    {
        printf("plist->data[%d]=%d\n", i, plist->data[i]);
    }
    return true;
}

bool list_add(plist_t plist, int data)
{
    /*对传递的参数进行检测*/
    if (plist == NULL)
    {
        printf("管理结构体异常\n");
        return false;
    }

    /*检测顺序表是否已满*/
    if (plist->last + 1 == plist->capaciity)
    {
        printf("顺序表已满\n");

        return false;
    }

    /*插入数据*/
    plist->last++;
    *(plist->data + plist->last) = data;
    return true;
}

plist_t list_delete(plist_t plist, int data)
{
    if (plist == NULL)
    {
        printf("管理结构体异常\n");
        return -1;
    }
    /*判断是否为i空表*/
    if (plist->last < 0)
    {
        printf("表为空\n");
        return -1;
    }

    /*得到被删除元素的位置*/
    int num = list_find(plist, data);
    if (num < 0)
    {
        printf("未找到需要删除的数据，删除失败\n");
        return -1;
    }
}

plist_t list_find(plist_t, int data)
{
    if (plist == NULL)
    {
        printf("管理结构体异常\n");
        return -1;
    }

    /*遍历数据进行查找*/
    int i;
    for (i = 0; i < plist->last; i++)
    {
        if (data == plist->data[i])
        {
            printf("查找数据成功,返回position=%d\n", i);
        }
    }
    printf("表中没有该%d数据\n", data);

    return -1;
}

plist_t list_move(plist_t plist,int num)
{
    
}
