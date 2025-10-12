#include<stdio.h>
#include<string.h>
int main()
{
    char str[18],cpy[18];
    char check[]={'1','0','X','9','8','7','6','5','4','3','2'};
    int a[17]={7,9,10,5,8,4,2,1,6,3,7,9,10,5,8,4,2};
    int i,sum,temp,year=0,month=0,day=0;
    printf("姓名：钟显博 学号：23013363\n");
    while(1)
    {
        i=0;
        sum=0;
        gets(str);
       while(str[i])
        {
            if(i==17)
                break;
            else
            {
            sum=sum+(str[i]-'0')*a[i];
            i++;
            }
        }
        for(int j=6;j<=9;j++)
        {
            year=year*10+(str[j]-'0');
        }
        month=10*(str[10]-'0')+str[11]-'0';
        day=10*(str[12]-'0')+str[13]-'0';
       if(check[sum % 11]==str[17])
       {
           printf("correct,出生年月为：%d年%d月%d日\n",year,month,day);
           year=0;
       }
       else
       printf("wrong\n");
    }
    return 0;
}
