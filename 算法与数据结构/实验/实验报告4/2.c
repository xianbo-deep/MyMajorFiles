#include<stdio.h>
#define N 13
void Print(int arr[]);
void swap(int *a,int *b)
{
    int t = *a; *a = *b; *b = t;
}

void Insertsort(int arr[],int n)
{
    int tmp,i,j;
    int arrcopy[n];
    for(int i = 0;i < n;i++) arrcopy[i] = arr[i];
    printf("²åÈëÅÅÐò£º\n");
    for(i = 1;i < n;i++)
    {
        tmp = arrcopy[i];
        for(j = i;j > 0 && arrcopy[j - 1] > tmp;j--)
            arrcopy[j] = arrcopy[j - 1];
        arrcopy[j] = tmp;
        printf("µÚ%dÌË£º",i);
        Print(arrcopy);
    }
    printf("\n");
}



void Bubblesort(int arr[],int n)
{
    int arrcopy[n];
    for(int i = 0;i < n;i++) arrcopy[i] = arr[i];
    printf("Ã°ÅÝÅÅÐò£º\n");
    for(int i = N - 1;i >= 0;i--)
    {
        for(int j = 0;j < i;j++)
        {
            if(arrcopy[j] > arrcopy[j + 1])
                swap(&arrcopy[j],&arrcopy[j + 1]);
        }
        printf("µÚ%dÌË£º",N - i);
        Print(arrcopy);
    }
    printf("\n");
}

void Selectsort(int arr[],int n)
{
    int tmp,min,i,j;
    int arrcopy[n];
    for(int i = 0;i < n;i++) arrcopy[i] = arr[i];
    printf("Ñ¡ÔñÅÅÐò£º\n");
    for(i = 0;i < n;i++)
    {
        min = i;
        for(j = i + 1;j < n;j++)
        {
            if(arrcopy[j] < arrcopy[min])
                min = j;
        }
        swap(&arrcopy[min],&arrcopy[i]);
        printf("µÚ%dÌË£º",i + 1);
        Print(arrcopy);
    }
    printf("\n");
}


void PercDown(int arr[],int r,int n)
{
    int x = arr[r];
    int i ,j;
    for(i = r;(i * 2 + 1) < n;i = j)
    {
        j = i * 2 + 1;
        if((j + 1 != n) && arr[j] < arr[j + 1])
            j += 1;
        if(x >= arr[j]) break;
        else arr[i] = arr[j];
    }
    arr[i] = x;
}

void Heapsort(int arr[],int n)
{
    int arrcopy[n];
    for(int i = 0;i < n;i++) arrcopy[i] = arr[i];
    int i,k;
    printf("¶ÑÅÅÐò£º\n");
    for(i = n/2 - 1;i >= 0;i--)
        PercDown(arrcopy,i,n);
    for(i = n - 1,k = 1;i > 0;i--,k++)
    {
        swap(&arrcopy[i],&arrcopy[0]);
        PercDown(arrcopy,0,i);
        printf("µÚ%dÌË£º",k);
        Print(arrcopy);
    }
    printf("\n");
}

int median3(int arr[],int left,int right)
{
    int center = (left + right) / 2;
    if(arr[left] > arr[center]) swap(&arr[left],&arr[center]);
    if(arr[left] > arr[right]) swap(&arr[left],&arr[right]);
    if(arr[right] < arr[center]) swap(&arr[right],&arr[center]);
    swap(&arr[center],&arr[right - 1]);
    return arr[right - 1];
}

void Quick_sort(int arr[],int left,int right,int *k)
{

    if(right - left <= 1)
    {
        if(right == left) return;
        if(arr[left] > arr[right]) swap(&arr[left],&arr[right]);
        return;
    }
    int mid = median3(arr,left,right);
    int l = left ,r = right - 1;
    while(l < r)
    {
        while (arr[++l] < mid);
        while (arr[--r] > mid);
        if(l < r) swap(&arr[l],&arr[r]);
    }
    swap(&arr[l],&arr[right - 1]);
    printf("µÚ%dÌË£º",(*k)++);
    Print(arr);
    Quick_sort(arr,left,l - 1,k);
    Quick_sort(arr,l + 1,right,k);
}

void Quicksort(int arr[],int n)
{
    printf("¿ìËÙÅÅÐò£º\n");
    int k = 1;
    int arrcopy[n];
    for(int i = 0;i < n;i++) arrcopy[i] = arr[i];
    Quick_sort(arrcopy,0,n - 1,&k);
}


void Shellsort(int arr[],int n)
{
    int arrcopy[n];
    for(int i = 0;i < n;i++) arrcopy[i] = arr[i];
    printf("Ï£¶ûÅÅÐò£º\n");
    int st,tmp,i,j;
    int Sedgewick[] = {109,41,19,5,1,0};
    for(st = 0;Sedgewick[st] > n;st++);
    for(int D = Sedgewick[st],k = 1;D > 0;D = Sedgewick[++st],k++)
    {
        for(i = D;i < n;i++)
        {
            tmp = arrcopy[i];
            for(j = i;j >= D && arrcopy[j - D] > tmp;j-=D)
                arrcopy[j] = arrcopy[j - D];
        arrcopy[j] = tmp;
        }
        printf("µÚ%dÌË£º",k);
        Print(arrcopy);
    }
    printf("\n");
}

void Print(int arr[])
{
    for(int i = 0;i < N;i++)
        printf("%d ",arr[i]);
    printf("\n");
}

int main()
{
    int arr[N] = {48,27,96,48,25,6,90,17,84,62,49,72,17};
    Insertsort(arr,N);
    Bubblesort(arr,N);
    Selectsort(arr,N);
    Heapsort(arr,N);
    Shellsort(arr,N);
    Quicksort(arr,N);
    return 0;
}
