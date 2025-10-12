#include<stdio.h>
long int fib(int n)
{
    int a;
    if(n==1)
        return 0;
    if(n==2)
      return 1;
      else
        return fib(n-1)+fib(n-2);
}int main()
{
    int n;
    for(n=1;n<=20;n++)
    {
    long int k=fib(n);
    printf("%2d ",n);
    printf("%5d\n",k);
    }
    printf("Ñ§ºÅ£º23013363 ÐÕÃû£ºÖÓÏÔ²©");
    return 0;
}
