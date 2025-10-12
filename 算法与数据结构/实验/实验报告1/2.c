# include<stdio.h>
# include<stdlib.h>
# include<string.h>
# include<ctype.h>
# define Max 100
struct Node
{
    char *data;
    int top;
    int max_size;
};

struct doubleNode
{
    double *data;
    int top;
};


typedef struct Node *stack;
typedef struct doubleNode *doublestack;


stack creat()
{
    stack s = (stack)malloc(sizeof(struct Node));
    s->data = (char *)malloc(sizeof(char)*Max);
    s->top = -1;
    s->max_size = Max;
    return s;
}

doublestack creatdstack()
{
    doublestack s = (doublestack)malloc(sizeof(struct doubleNode));
    s->data = (double *)malloc(sizeof(double)*Max);
    s->top = -1;
    return s;
}

int isempty(stack s)
{
    return (s->top == -1);
}


void push(stack s,char val)
{
    s->data[++(s->top)] = val;
}

void pushdouble(doublestack s,double val)
{
    s->data[++(s->top)] = val;
}

char pop(stack s) // 弹出栈顶元素
{
    return(s->data[(s->top)--]);
}

double popdouble(doublestack s) // 弹出栈顶元素
{
    return(s->data[(s->top)--]);
}


char peek(stack s) // 返回栈顶元素
{
    return(s->data[s->top]);
}

int issign(char *c,int i) // 判断是正（负）号还是运算符
{
    if(!i || (!isdigit(c[i - 1]) && (c[i - 1] != ')')))
        return 1;
    else
        return 0;
}

int priority(char op) // 判断运算符优先级
{
    switch(op)
    {
        case '+':
        case '-':
            return 1;  // '+' 和 '-' 的优先级是 1
        case '*':
        case '/':
            return 2;  // '*' 和 '/' 的优先级是 2
        case '(':
            return 0;  // '(' 的优先级最低
        default:
            return -1; // 非法操作符
    }
}



char getop(char *s,int *i,char *pf,int *j)
{
    if(isdigit(s[(*i)])) //判断是不是数字
    {
        while(isdigit(s[(*i)]) || (s[(*i)] == '.')) //读取所有数字，包括小数点
            pf[(*j)++] = s[(*i)++];
        pf[(*j)++] = ' ';
        (*i)--;
        return '0'; //结束的标志
    }
    switch(s[(*i)])  //判断运算符
    {
    case'+':
        if(issign(s,(*i)))
        {
            (*i)++;
            return getop(s,i,pf,j);
        }
        else
            return '+';
    case'-':
        if(issign(s,(*i)))
        {
            pf[(*j)++] = '-';
            (*i)++;
            return getop(s,i,pf,j);
        }
        else
            return '-';
    default:
        return s[(*i)];
    }

}

double cau(char *str)
{
    doublestack s = creatdstack();
    double op1,op2;
    char *token = strtok(str," ");
    while(token != NULL)
    {
    if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1])))  // 处理操作数（正负数）
    {
        pushdouble(s, atof(token));  // 将操作数转换为 double 并压入栈
    }
    else
    {
        op2 = popdouble(s);
        op1 = popdouble(s);
        switch(token[0])
        {
            case '+': pushdouble(s, op1 + op2); break;
            case '-': pushdouble(s, op1 - op2); break;
            case '*': pushdouble(s, op1 * op2); break;
            case '/':
                if(op2 != 0.0)
                    pushdouble(s, op1 / op2);
                else
                    printf("错误，分母为0\n");
                break;
            default:
                printf("ERROR 未知运算符\n");
                return 0;
        }
    }
    token = strtok(NULL, " ");
    }
    return popdouble(s);
}


void topf(char *str)
{
    int i,j,l;
    char pf[2*Max];
    char op;
    stack s;

    s = creat();
    l = strlen(str);
    j = 0;
    for(i = 0;i < l;i++)
    {
        op = getop(str,&i,pf,&j);
        if(op == '0') continue; // 判断是不是结束的标志
        switch(op) //判断运算符
        {
        case '(':
            push(s,'(');
            break;
        case ')':
            while(peek(s) != '(')
            {
                pf[j++] = pop(s);
                pf[j++] = ' ';
            }
            pop(s);
            break;
        default:
            while(!isempty(s) && peek(s) != '(' && (priority(op) <= priority(peek(s))))
            {
                pf[j++] = pop(s);
                pf[j++] = ' ';
            }
            push(s,op);
            break;
        }
    }
    while(!isempty(s)) // 当栈不为空，弹出所有运算符
    {
        pf[j++] = pop(s);
        pf[j++] = ' ';
    }
    pf[j - 1] = '\0';
    printf("后缀表达式：%s\n",pf);
    printf("计算结果：%.4lf",cau(pf)); //进行计算
    return ;
}

int main()
{
    char str[Max];
    printf("请输入中缀表达式：");
    scanf("%s",str);
    topf(str);
    return 0;
}
