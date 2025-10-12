#include<stdio.h>
struct Node
{
    int val;
    struct Node *lchild;
    struct Node *rchild;
};

typedef struct Node* r;

r creat(int value)
{
    r root = (r)malloc(sizeof(struct Node));
    root->val = value;
    root->lchild = NULL;
    root->rchild = NULL;
    return root;
}

r insert(r root,int val)
{
    if(root == NULL)
        return creat(val);
    if((rand() % 2) == 0)
        root->lchild = insert(root->lchild,val);
    else
        root->rchild = insert(root->rchild,val);
    return root;
}

r insert_BST(r root, int val)
{
    if(root == NULL)
        return creat(val);
    if(root->val > val)
        root->lchild = insert_BST(root->lchild,val);
    else if(root->val < val)
        root->rchild = insert_BST(root->rchild,val);
    else
        root->rchild = insert_BST(root->rchild,val);
    return root;
}

void inorder_search(r root)
{
    if(root == NULL)
        return;
    inorder_search(root->lchild);
    printf("%d " ,root->val);
    inorder_search(root->rchild);
    return;
}

int judge(r root)
{
    if(root == NULL)
        return 1;
    if((root->lchild != NULL && root->val < root->lchild->val) || (root->rchild != NULL && root->val > root->rchild->val))
        return 0;
    if (!judge(root->lchild) || !judge(root->rchild))
        return 0;
    return 1;
}



int main()
{
    srand((unsigned int)time(NULL));
    r root = NULL;
    r root_BST = NULL;
    int num;
    printf("请输入节点个数：");
    scanf("%d",&num);
    for(int i = 0;i < num;i++)
    {
        if(root == NULL)
            root = creat(rand() % 100);
        root = insert(root,rand() % 100);
        if(root_BST == NULL)
            root_BST = creat(rand() % 100);
        root_BST = insert_BST(root_BST,rand() % 100);
    }
    printf("root:");
    inorder_search(root);
    printf("\n");
    if(judge(root))
        printf("这是二叉搜索树\n");
    else
         printf("这不是二叉搜索树\n");
    printf("root_BST:");
    inorder_search(root_BST);
    printf("\n");
    if(judge(root_BST))
        printf("这是二叉搜索树");
    else
         printf("这不是二叉搜索树");
    return 0;
}
