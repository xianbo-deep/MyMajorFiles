#include<stdio.h>
struct Node
{
    int data;
    struct Node *next;
};

typedef struct Node *List;

List get_new_node(int val)
{
    List node = (List)malloc(sizeof(struct Node));
    node->data = val;
    node->next = NULL;
    return node;
}



List insert(List head,int val)
{
    List node = get_new_node(val);
    List p = head;
    while(p->next)
        p = p->next;
    p->next = node;
    node->next = NULL;
    //返回虚拟头节点
    return head;
}


List reverse(List L,int k)
{
    List new_head = NULL;
    List pre_tail = NULL;
    List curr = L->next,tail = L->next;
    int t;
    while(curr)
    {
        t = k;
        int j = t;
        List prev = NULL;
        List temp = curr;
        while(temp && j > 0)
        {
            temp = temp->next;
            j--;
        }
        if(j > 0) break;
        while(curr && (t--))
        {
            List Next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = Next;
        }
        if(!new_head) new_head = prev;
        if(pre_tail) pre_tail->next = prev;
        pre_tail = tail;
        tail->next = curr;
        tail = curr;
    }
    L->next = new_head;
    return L;
}

void sort(List L)
{
    List sorted = L->next;
    List next;
    L->next = NULL;
    while(sorted)
    {
        next = sorted->next;
        List prev = L;
        while(prev->next != NULL && prev->next->data > sorted->data)
            prev = prev->next;
        sorted->next = prev->next;
        prev->next = sorted;
        sorted = next;
    }
}
void Print(List head)
{
    List p = head->next;
    while(p)
    {
        printf("%d ",p->data);
        p = p->next;
    }
    printf("\n");
    return ;
}


void clear(List head)
{
    List temp = NULL;
    List p = head;
    head = head->next;
    while(head)
    {
        temp = head->next;
        free(head);
        head = temp;
    }
    //释放虚拟头节点
    free(p);
    return ;
}

int main()
{
    int k;
    scanf("%d",&k);
    srand((unsigned)time(NULL));
    //创建虚拟头节点
    List head = get_new_node(0);
    List head_ = get_new_node(0);
    for(int i = 0;i < 11;i++)
        head = insert(head,i);
    for(int i = 0;i < 10;i++)
        head_ = insert(head_,rand() % 50);
    head = reverse(head,k);
    sort(head_);
    Print(head);
    Print(head_);
    clear(head);
}
