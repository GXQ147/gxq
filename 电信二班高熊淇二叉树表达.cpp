#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// 定义二叉链表的结点结构 BiTNode 和指向二叉链表的头指针 BiTree
typedef struct Node
{
    char data;  // 存储运算符或数字（用char更直观，也可改int）
    struct Node *lchild, *rchild;
} BiTNode, *BiTree;

int N;  // 声明全局变量N，用于存放表达式字符串的长度

// 创建以二叉链表形式存储的二叉树（这里用完全二叉树数组结构模拟构造）
BiTree CreateBiTree(char *nodelist, int position)
{
    BiTree p;
    if (position >= N || nodelist[position] == '\0') {
        return NULL;
    }
    p = (BiTree)malloc(sizeof(BiTNode));
    p->data = nodelist[position];
    p->lchild = CreateBiTree(nodelist, 2 * position + 1);  // 左孩子下标：2i+1
    p->rchild = CreateBiTree(nodelist, 2 * position + 2);  // 右孩子下标：2i+2
    return p;
}

// 递归计算表达式的值
int EvaluateExpression(BiTree T)
{
    if (T == NULL) return 0;
    // 如果是叶子节点（数字），直接返回其数值
    if (isdigit(T->data)) {
        return T->data - '0';
    }
    // 递归计算左右子树的值
    int leftVal = EvaluateExpression(T->lchild);
    int rightVal = EvaluateExpression(T->rchild);
    // 根据根节点的运算符计算结果
    switch (T->data)
    {
        case '+': return leftVal + rightVal;
        case '-': return leftVal - rightVal;
        case '*': return leftVal * rightVal;
        case '/': return leftVal / rightVal;
        default: return 0;
    }
}

int main()
{
    // 表达式(1+2)*(6-3)对应的完全二叉树数组存储：根*，左+，右-，左1、2，右6、3
    char exprTree[] = {'*', '+', '-', '1', '2', '6', '3'};
    N = sizeof(exprTree) / sizeof(exprTree[0]);
    
    BiTree T = CreateBiTree(exprTree, 0);
    int result = EvaluateExpression(T);
    
    printf("表达式(1+2)*(6-3)的值为：%d\n", result);
    return 0;
}
