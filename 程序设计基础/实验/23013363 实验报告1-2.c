#include<stdio.h>
#include<stdlib.h>
int add(int a,int b,int *t,FILE *fp)
{
    int c;
    char ch;
    printf("%d+%d=",a,b);
    scanf("%d",&c);
    ch=getchar();
    if(c==(a+b))
        *t+=1;
    fprintf(fp,"%d+%d=%d",a,b,c);
    fputc(ch,fp);
}
int sub(int a,int b,int *t,FILE *fp)
{
    int c;
    char ch;
    printf("%d-%d=",a,b);
    scanf("%d",&c);
    ch=getchar();
    if(c==(a-b))
        *t+=1;
    fprintf(fp,"%d-%d=%d",a,b,c);
    fputc(ch,fp);
}
int mul(int a,int b,int *t,FILE*fp)
{
      int c;
      char ch;
      printf("%d*%d=",a,b);
      scanf("%d",&c);
      ch=getchar();
      if(c==(a*b))
        *t+=1;
      fprintf(fp,"%d*%d=%d",a,b,c);
      fputc(ch,fp);
}
int Div(float a,float b,int *t,FILE *fp)
{
    float d;
    char ch;
    float c=round((a/b)*100)/100;
    printf("%f",c);
    printf("%.2f/%.2f=",a,b);
    scanf("%f",&d);
    ch=getchar();
    if(d==c)
        *t+=1;
    fprintf(fp,"%.2f/%.2f=%.2f",a,b,d);
    fputc(ch,fp);
}
int main()
{
     int number,a,b,count=1,right=0;
     char ch;
     FILE*fp;
     fp=fopen("result.txt","w");
     srand((unsigned) time (NULL));
     printf("计算练习，电脑随机生成5道题目\n");
     printf("十以内加、减、乘、除(四舍五入保留两位小数),请答题：\n");
     while(count<=5)
     {
    number=rand()%3;
     switch(number)
     {
     case 1:
        a=rand()%20+1;
        b=rand()%20+1;
        add(a,b,&right,fp);
        count++;
        break;
    case 2:
        a=rand()%20+1;
        b=rand()%20+1;
        sub(a,b,&right,fp);
        count++;
        break;
    case 3:
        a=rand()%20+1;
        b=rand()%20+1;
        mul(a,b,&right,fp);
        count++;
        break;
    default:
        a=rand()%20+1;
        b=rand()%20+1;
        Div(a,b,&right,fp);
        count++;
        break;
     }
     }
     printf("正确率为：%d%%\n",(right*100/5));
     fprintf(fp,"正确率为：%d%%\n\n",(right*100/5));
     count=1;
     right=0;
     while(1)
     {
         printf("是否继续，如果是输入Y，否则输入N\n");
         ch=getchar();
    if(ch=='Y')
    {
     while(count<=5)
     {
    number=rand()%3;
     switch(number)
     {
     case 1:
        a=rand()%20+1;
        b=rand()%20+1;
        add(a,b,&right,fp);
        count++;
        break;
    case 2:
        a=rand()%20+1;
        b=rand()%20+1;
        sub(a,b,&right,fp);
        count++;
        break;
    case 3:
        a=rand()%20+1;
        b=rand()%20+1;
        mul(a,b,&right,fp);
        count++;
        break;
    default:
        a=rand()%20+1;
        b=rand()%20+1;
        Div(a,b,&right,fp);
        count++;
        break;
      }
     }
     printf("正确率为：%d%%\n",(right*100/5));
     fprintf(fp,"正确率为：%d%%\n\n",(right*100/5));
     count=1;
     right=0;
    }
    else if(ch='N')
    {
        printf("姓名：钟显博 学号：23013363");
        fclose(fp);
        return 0;
    }
   }
   return 0;
}
