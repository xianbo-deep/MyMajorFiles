#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define N 20
void sorted(char (*temp)[N])
{
    char ftemp[N];
    int i,j;
    for(j=0;j<10;j++)
    {
        for(i=0;i<10-j;i++)
        {
        if(strcmp(temp[i],temp[i-1])<0)
        {
            strcpy(ftemp,temp[i]);
            strcpy(temp[i],temp[i-1]);
            strcpy(temp[i-1],ftemp);
        }
      }
    }
}
int main()
{
    FILE*fp;
    int i=0,result=0;
    char sh[N];
    char temp[N][N];
    char city[N];
    char cpy[N];
    fp=fopen("city.txt","r");
    while(!feof(fp))
    {
    fgets(city,N,fp);
    strcpy(temp[i],city);
    i++;
    }
    sorted(temp);
    for(i=0;i<10;i++)
    {
        printf("%s",temp[i]);
    }
    scanf("%s",sh);
    for(i=0;i<10;i++)
    {
        strcpy(cpy,temp[i]);
        cpy[strlen(cpy)-1]='\0';
        if(strcmp(sh,cpy)==0)
            result=1;
    }
    if(result)
        printf("查到这个城市！\n");
    else
        printf("没有找到这个城市！\n");
    fclose(fp);
    printf("姓名：钟显博 学号：23013363\n");
    return 0;
}
