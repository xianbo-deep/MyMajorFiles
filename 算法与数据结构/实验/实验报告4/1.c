#include<stdio.h>
#include<time.h>
void swap(int *a,int *b)
{
    int t = *a; *a = *b; *b = t;
}

void PercDown(int arr[],int r,int n)
{
    int i ,j;
    int x = arr[r];
    for(i = r;(i * 2) <= n;i = j)
    {
        j = i * 2;
        if((j + 1 <= n) && arr[j] < arr[j + 1])
            j++;
        if(arr[j] <= x) break;
        else arr[i] = arr[j];
    }
    arr[i] = x;
}


void Heapsort(int arr[],int n,int m)
{
    for(int i = n / 2;i >= 1;i--)
        PercDown(arr,i,n);

    for(int i = n;i > n - m;i--)
    {
        swap(&arr[i],&arr[1]);
        PercDown(arr,1,i - 1);
    }
}

void Print(int arr[],int n,int m)
{
    for(int i = n;i > n - m;i--)
        printf("%d ",arr[i]);
    printf("\n");
}

void PrintALL(int arr[],int n)
{
    for(int i = 1;i <= n;i++)
        printf("%d ",arr[i]);
    printf("\n");
}


void Test(int arr[],int N,int M)
{
    srand((unsigned)time(NULL));
    for(int i = 1;i <= N;i++)
     arr[i] = rand() % 100;
   printf("排序前：");
   PrintALL(arr,N);
   Heapsort(arr,N,M);
   printf("排序后：");
   PrintALL(arr,N);
   printf("前M个元素：");
   Print(arr,N,M);
}

int Judge(int N,int M)
{
    if(N < M || M <= 0)
   {
       printf("输入有误");
       return 1;
   }
   return 0;
}
int main()
{
   int N,M;
   printf("请输入人数：");
   scanf("%d",&N);
   printf("请输入要查找的前M个的数量：");
   scanf("%d",&M);
   if(Judge(N,M)) return 0;
   int arr[N + 1];
   Test(arr,N,M);
   return 0;
}
