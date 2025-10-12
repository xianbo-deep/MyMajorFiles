#include<stdio.h>
#define MAX_SIZE 100
// 初始化队列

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

int maxwidth(r root)
{
    if(root == NULL)
        return 0;
    int max_width = 0;
    r queue[MAX_SIZE];
    int front = 0,rear = 0;
    int curr_width = 0;
    queue[rear++] = root;
    int height = 1;
    while(front < rear)
    {
        int width = rear - front;
        curr_width = width;
        if(curr_width > max_width)
            max_width = curr_width;
        printf("第%d层：",height);
        for(int i = 0;i < width;i++)
        {
            r node = queue[front++];
            printf("%d ",node->val);
            if(node->lchild != NULL)
                queue[rear++] = node->lchild;
            if(node->rchild != NULL)
                queue[rear++] = node->rchild;
        }
        printf("\n");
        height++;
    }
    return max_width;
}
int main()
{
    srand((unsigned int)time(NULL));
    int num;
    printf("请输入节点个数：");
    scanf("%d",&num);
    r root = NULL;
    for(int i = 0;i < num;i++)
    {
        if(root == NULL)
            root = creat(rand() % 50);
        insert(root,rand() % 50);
    }
    printf("二叉树最大宽度为：%d",maxwidth(root));
    return 0;
}
