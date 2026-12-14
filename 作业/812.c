#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "drawtree.h"

typedef int data_type;

//节点设计
typedef struct tree
{
    data_type data;

    struct tree *L;
    struct tree *R;    
    
}Node,*P_Node;


P_Node Init_Tree(data_type num)
{
    P_Node new = calloc(1,sizeof(Node));

    if(new == NULL)
        return NULL;   

    //初始化结点的指针域
    new->L = NULL;
    new->R = NULL;

    //初始化数据域
    new->data = num;

    return new;
}

// 先序遍历
void Display_Tree_1(P_Node root)
{
    if(root == NULL)
    {
        return ;
    }
    //先访问根节点
    printf("%d ",root->data);

    //然后访问左右节点
    Display_Tree_2(root->L);
    Display_Tree_2(root->R);   

}


//中序遍历
void Display_Tree_2(P_Node root)
{
    if(root == NULL)
    {
        return ;
    }

    //先访问左节点
    Display_Tree(root->L);

    //然后访问根节点
    printf("%d ",root->data);

    //访问右节点
    Display_Tree(root->R);
}


// 后序遍历
void Display_Tree_3(P_Node root)
{
    if(root == NULL)
    {
        return ;
    }

    //访问左右节点
    Display_Tree_3(root->L);
    Display_Tree_3(root->R);   

    //然后访问根节点
    printf("%d ",root->data);
}

//销毁二叉树
P_Node Destroy_Tree(P_Node root)
{
    if(root == NULL)    //如果root为空，则直接开始递归返回
    {
        return NULL;
    }

    //销毁左子树
    if(root->L!=NULL)
    {
        Destroy_Tree(root->L);
        root->L=NULL;
    }

    //销毁右子树
    if(root->R!=NULL)
    {
        Destroy_Tree(root->R);
        root->R=NULL;
    }

    //销毁父节点
    if(root!=NULL)
    {
        free(root);
        root=NULL;
    }

    return root;
}

P_Node Remove_Tree(P_Node root,data_type num)
{

    P_Node tmp;
    if(root == NULL)    //如果root为空，则直接开始递归返回
    {
        return NULL;

    }

    if(root->data < num)
    {
        //向树的右边来进行搜索
        root->R = Remove_Tree(root->R,num);
    }
    else if(root->data > num)
    {
        //向树的左边来进行搜索
        root->L = Remove_Tree(root->L,num);

    }
    else{
        //如果当前需要删除的节点为叶子节点，则可以直接free 返回NULL
        if(root->L == NULL && root->R == NULL)
        {

            free(root);
            return NULL;
        }
        else if(root->L!=NULL)
        {
            // 通过tmp一直往左子树的最右边走，直到tmp的右脚为空（就是找到左边的最大节点）
            for(tmp = root->L; tmp->R!=NULL; tmp=tmp->R);
   
            //使用tmp的数据覆盖root的数据
            root->data = tmp->data;

            //把tmp从二叉树当中来进行删除
            root->L = Remove_Tree(root->L,tmp->data);

        }
        else if(root->R!=NULL)
        {
            // 通过tmp一直往右子树的最左边走，直到tmp的左脚为空（就是找到右边的最小节点）
            for(tmp = root->R; tmp->L!=NULL; tmp=tmp->L);
      
            //使用tmp的数据覆盖root的数据
            root->data = tmp->data;

            //把tmp从二叉树当中来进行删除
            root->R = Remove_Tree(root->L,tmp->data);

        }
    }

    return root;
}


P_Node Ins_Tree(P_Node root,P_Node new)
{
    if(root == NULL)
    {
        return new;
    }

    // 给新节点找到合适的位置
    if(new->data < root->data)
    {
        /* 把新节点存入当前节点的左边 */
        root->L = Ins_Tree(root->L,new);

    }
    else
    {
        /* 把新节点存入当前节点的右边 */
        root->R = Ins_Tree(root->R,new);       
    }

    return root;
}


int main(int argc, char const *argv[])
{
    int num_tbl[10]={40,60,30,45,55,70,20,35,42,47};

    //创建根节点，其数据为50
    P_Node root = Init_Tree(50);

    //插入节点
    for(int i=0; i<=9; i++)
    {
        //根据num_tbl创建节点
        P_Node new = Init_Tree(num_tbl[i]);
        Ins_Tree(root,new);    
    }

    draw(root);

    //先序遍历
    printf("先序遍历:");
    Display_Tree_1(root);
    printf("\n");

    //中序遍历
    printf("中序遍历:");
    Display_Tree_2(root);
    printf("\n");

    //后序遍历
    printf("后序遍历:");
    Display_Tree_3(root);
    printf("\n");


    // Remove_Tree(root,40);
    // draw(root);

    // root=Destroy_Tree(root);

    // printf("中序遍历:");
    // Display_Tree(root);
    // printf("\n");
    return 0;
}
