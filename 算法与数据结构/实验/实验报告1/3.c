#include<stdio.h>
#define Max 100
struct Node
{
    int data[Max];
    int head;
    int tail;
    int size;
};

typedef struct Node *deque;

void init(deque d)
{
    d->head = -1;
    d->tail = -1;
    d->size = 0;
}

int isempty(deque d)
{
    return d->size == 0;
}

int isfull(deque d)
{
    return (d->tail + 1) % Max == d->head;
}



void Push(deque d,int x)
{
    if(isfull(d))
        return ;
    if(isempty(d))
        d->head = d->tail = 0;
    else
        d->head = (d->head - 1 + Max) % Max;
    d->data[d->head] = x;
    d->size++;
    return;
}

int Pop(deque d)
{
    if(isempty(d))
        return -1;
    int temp = d->data[d->head];
    d->head = (d->head + 1) % Max;
    d->size--;
    if(isempty(d))
        d->head = d->tail = -1;
    return temp;
}

void Inject(deque d,int x)
{
    if(isfull(d))
        return;
    if(isempty(d))
    {
        d->head = d->tail = 0;
    }
    else
    {
        d->tail = (d->tail + 1) % Max;
    }
    d->data[d->tail] = x;
    d->size++;
    return ;
}

int Eject(deque d)
{
    if(isempty(d))
        return -1;
    int temp = d->data[d->tail];
    d->tail = (d->tail - 1 + Max) % Max;
    d->size--;
    if(isempty(d))
        d->head = d->tail = -1;
    return temp;
}


int main()
{
    deque d = (deque)malloc(sizeof(struct Node));
    init(d);
    int n1,n2,n3,n4;
    scanf("%d %d %d %d",&n1,&n2,&n3,&n4);
    Push(d,n1);
    Push(d,n2);
    Inject(d,n3);
    Inject(d,n4);
    printf("%d ",Pop(d));
    printf("%d ",Pop(d));
    printf("%d ",Eject(d));
    printf("%d ",Eject(d));
    free(d);
}
