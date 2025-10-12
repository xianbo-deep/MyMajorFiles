#include<stdio.h>
#include<math.h>
#define MAX_SIZE 100
#define MIN -INFINITY
int tree[MAX_SIZE];

void inittree()
{
    for(int i = 0;i < MAX_SIZE;i++)
    {
        tree[i] = MIN;
    }
    return;
}

void insert(int pos,int val)
{
    if(pos < MAX_SIZE)
        tree[pos] = val;
    else
        printf("超出最大容量");
}

int find(int i,int j)
{
    while(i != j)
    {
        if(i > j)
            i /= 2;
        else
            j /= 2;
    }
    return i;
}

void print(int num)
{
    for(int i = 1;i < num;i++)
        printf("%d ",tree[i]);
}
int main()
{
    srand((unsigned int)time(NULL));
    int num;
    printf("请输入节点个数：");
    scanf("%d",&num);
    for(int i = 1;i <= num;i++)
        insert(i,rand() % 30);
    print(num);
    printf("\n");
    int i = rand() % num + 1;
    int j = rand() % num + 1;
    printf("结点1编号：%d  结点2编号：%d\n",i,j);
    printf("祖先结点的编号：%d",find(i,j));
    return 0;
}
