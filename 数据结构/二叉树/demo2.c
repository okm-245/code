#include <stdio.h>
#include <stdlib.h>

// 定义二叉树节点结构体
typedef struct tree {
    char data; // 数据域，存储字符
    struct tree *L; // 左子节点指针
    struct tree *R; // 右子节点指针
} Node, *P_Node;

// 创建新节点的函数
P_Node Init_Tree(char num) {
    P_Node new = (P_Node)malloc(sizeof(Node)); // 动态分配内存
    if (new == NULL) return NULL; // 检查内存分配是否成功
    new->data = num; // 初始化数据域
    new->L = new->R = NULL; // 初始化左右子节点指针为NULL
    return new; // 返回新创建的节点
}

// 根据中序遍历结果重构二叉搜索树的函数
P_Node Construct_Tree(char *inorder, int in_start, int in_end, char *postorder, int post_start, int post_end) {
    if (in_start > in_end || post_start > post_end) return NULL; // 检查索引范围

    // 后序遍历的第一个元素是根节点
    char root_val = postorder[post_start];
    P_Node root = Init_Tree(root_val); // 创建根节点

    // 分割中序遍历数组为左右子树
    int in_mid = in_start + (in_end - in_start) / 2;

    // 递归构造左子树
    root->L = Construct_Tree(inorder, in_start, in_mid, postorder, post_start + 1, post_end);

    // 递归构造右子树
    root->R = Construct_Tree(inorder, in_mid + 1, in_end, postorder, post_start + 2, post_end);

    return root; // 返回构造的树的根节点
}

// 前序遍历的函数
void Display_Tree_1(P_Node root) 
{
    if (root == NULL) {
        return; // 如果当前节点为NULL，则返回
    }
    // 先访问根节点
    printf("%c ", root->data);

    // 然后访问左右节点
    Display_Tree_1(root->L);
    Display_Tree_1(root->R);
}



int main() {
    char inorder[] = {'B', 'D', 'C', 'E', 'A', 'F', 'H', 'G'}; // 中序遍历结果
    char postorder[] = {'D', 'E', 'C', 'B', 'H', 'G', 'F', 'A'}; // 后序遍历结果
    int in_start = 0, in_end = sizeof(inorder) / sizeof(inorder[0]) - 1; // 中序遍历的起始和结束索引
    int post_start = 0, post_end = sizeof(postorder) / sizeof(postorder[0]) - 1; // 后序遍历的起始和结束索引

    P_Node root = Construct_Tree(inorder, in_start, in_end, postorder, post_start, post_end); // 重构二叉搜索树

    // 输出前序遍历结果
    printf("前序遍历: ");
   
    Display_Tree_1(root);
    printf("\n");

    // 这里可以添加代码来遍历和打印树，验证结果

    return 0;
}