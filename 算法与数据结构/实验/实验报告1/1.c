#include<stdio.h>
struct Node
{
    //系数
    int coef;
    //指数
    int expon;
    struct Node *next;
};

typedef struct Node *N;

void attach(int c,int e,N *head)
{
    N node;
    node =(N)malloc(sizeof(struct Node));
    node->coef = c;
    node->expon = e;
    node->next = NULL;
    //判断是否为NULL
    if(*head == NULL)
        *head = node;
    //和头节点比较
    else if(e >(*head)->expon)
    {
        node->next = *head;
            *head = node;
    }
    //表明插入点在头节点后面
    else
    {
        N temp = *head;
        //检查头节点是否需要合并
        if(temp->expon == e)
        {
            temp->coef += c;
            if(temp->coef == 0)
            {
                N prev = temp;
                (*head) = (*head)->next;
                free(prev);
            }
            free(node);
            return;
        }
        //找插入位置
        while(temp->next != NULL && temp->next->expon >= e)
        {
            //找到指数相同的项
            if(temp->next->expon == e)
            {
                temp->next->coef += c;
                if(temp->next->coef == 0)
                {
                    N prev = temp->next;
                    temp->next = prev->next;
                    free(prev);
                }
                free(node);
                return;
            }
                temp = temp->next;
        }
        node->next = temp->next;
        temp->next = node;
    }
    return ;
}


N readp()
{
    int n,c,e;
    N head = NULL;
    scanf("%d",&n);
    while(n--)
    {
        scanf("%d %d",&c,&e);
        attach(c,e,&head);
    }

    return head;
}

N mult(N P1,N P2)
{
    N head = NULL;
    while(P1)
    {
        N temp_P2 = P2;
        while(temp_P2)
        {
            attach(P1->coef * temp_P2->coef,P1->expon + temp_P2->expon,&head);
            temp_P2 = temp_P2->next;
        }
        P1 = P1->next;
    }
    return head;
}

N add(N P1,N P2)
{
    N head = NULL;
    while(P1 && P2)
    {
        if(P1->expon == P2->expon)
        {
            if(P1->coef + P2->coef != 0)
                attach(P1->coef + P2->coef,P1->expon,&head);
            P1 = P1->next;
            P2 = P2->next;
        }
        else if(P2->expon > P1->expon)
        {
            attach(P2->coef,P2->expon,&head);
            P2 = P2->next;
        }
        else
        {
            attach(P1->coef,P1->expon,&head);
            P1 = P1->next;
        }
    }
    while(P1)
    {
        attach(P1->coef,P1->expon,&head);
        P1 = P1->next;
    }
    while(P2)
    {
        attach(P2->coef,P2->expon,&head);
        P2 = P2->next;
    }
    return head;
}

void Print(N P)
{
    if(P == NULL) return ;
    while(P)
    {
        printf("%d %d ",P->coef,P->expon);
        P = P->next;
    }
    printf("\n");
    return;
}
int main()
{
    N P1,P2,PP,PS;
    P1 = readp();
    P2 = readp();
    printf("多项式乘法：");
    PP = mult(P1,P2);
    Print(PP);
    printf("多项式加法：");
    PS = add(P1,P2);
    Print(PS);
    return 0;
}


