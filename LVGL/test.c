#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

//货物信息结构体
struct link_node
{
    char jpgpath[128];                  //存放图片路径名
    char cname[64];                     //中文商品名
    char name[32];                      //英文商品名
    float price;                        //商品价格
    int number;                         //商品数量
};

//结构体初始化
struct link_node *request_link_node(void)
{
    struct link_node *new_node;

    new_node = malloc(sizeof(struct link_node));//申请内存
    if(new_node == NULL)                        //判断链表节点是否申请成功
    {
        perror("申请节点失败\n");
        return NULL;
    }

    return new_node;
}

int main(void)
{
    struct link_node *new_node;
    new_node = request_link_node();
    char buff[1024]={0};

    FILE *fp;

    fp = fopen("goods.txt", "w+");
    if(fp == NULL)
    {
        perror("open fail");
        return -1;
    }

    while(1)
    {
        printf("input jpgpath:\n");
        scanf("%s", new_node->jpgpath);
        printf("input cname:\n");
        scanf("%s", new_node->cname);
        printf("input name:\n");
        scanf("%s", new_node->name);
        printf("input price:\n");
        scanf("%f", &new_node->price);
        printf("input number:\n");
        scanf("%d", &new_node->number);
        
        fprintf(fp, "%s %s %s %f %d\n", new_node->jpgpath, new_node->cname, new_node->name, new_node->price, new_node->number);
        printf("determine?\n");
        scanf("%s", buff);
        if(strcmp(buff, "exit")==0)
        {
            break;
        }
    }

    fclose(fp);

    return 0;
}