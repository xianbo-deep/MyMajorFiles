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

void preorder_search(r root)
{
    if(root == NULL)
        return;
    printf("%d ",root->val);
    preorder_search(root->lchild);
    preorder_search(root->rchild);
}

void inorder_search(r root,int *inorder,int *index)
{
    if(root == NULL)
        return;
    inorder_search(root->lchild,inorder,index);
    printf("%d ",root->val);
    inorder[(*index)++] = root->val;
    inorder_search(root->rchild,inorder,index);
}

void postorder_search(r root,int *postorder,int *index)
{
    if(root == NULL)
        return;
    postorder_search(root->lchild,postorder,index);
    postorder_search(root->rchild,postorder,index);
    printf("%d ",root->val);
    postorder[(*index)++] = root->val;
}

int find(int *inorder,int front,int near,int val)
{
    for(int i = front;i <= near;i++)
        if(inorder[i] == val)
            return i;
    return -1;
}

r buildtree(int *inorder,int *postorder,int front,int near,int *postorderindex)
{
    if (front > near)
        return NULL;
    int val = postorder[(*postorderindex)--];
    int index = find(inorder, front, near, val);
    r new_root = creat(val);
    new_root->rchild = buildtree(inorder, postorder, index + 1, near, postorderindex);
    new_root->lchild = buildtree(inorder, postorder, front, index - 1, postorderindex);
    return new_root;
}


int main()
{
    srand((unsigned int)time(NULL));
    int num;
    printf("请输入节点个数：");
    scanf("%d",&num);
    // 初始化中序、前序遍历数组
    int inorder[num],postorder[num];
    int inorderindex = 0,postorderindex = 0;
    r root = NULL;
    for(int i = 0;i < num;i++)
    {
        if(root == NULL)
            root = creat(rand() % 100);
        root = insert(root,rand() % 100);
    }
    printf("中序遍历结果：");
    inorder_search(root,inorder,&inorderindex);
    printf("\n");
    printf("后序遍历结果：");
    postorder_search(root,postorder,&postorderindex);
    printf("\n");
    printf("前序遍历结果：");
    preorder_search(root);
    printf("\n");
    // 重建树
    postorderindex--;
    printf("由中序遍历和后序遍历获得前序遍历：");
    r new_root = buildtree(inorder,postorder,0,inorderindex - 1,&postorderindex);
    preorder_search(new_root);
    return 0;
}
