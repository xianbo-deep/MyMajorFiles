#include<stdio.h>
#define INFINITY 65535
#define MAX 10
int dist[MAX];
int visited[MAX];
struct GNode{
    int Nv;
    int Ne;
    int G[MAX][MAX];
    int data[MAX];
};

typedef struct GNode *MGraph;

struct ENode{
    int v1,v2;
    int weight;
};

typedef struct ENode *Edge;

MGraph creat(int n)
{
    MGraph graph = (MGraph)malloc(sizeof(struct GNode));
    graph->Nv = n;
    graph->Ne = 0;
    for(int i = 0;i < n;i++)
    {
        for(int j = 0;j < n;j++)
            graph->G[i][j] = INFINITY;
    }
    return graph;
}

MGraph build()
{
    MGraph graph;
    Edge E;
    graph = creat(MAX);
    Insert(graph);
    for(int i = 0;i < MAX;i++)
        graph->data[i] = i;
    return graph;

}

void Insert(MGraph graph)
{
    FILE *file;
    char ch;
    int data;
    int i = 0, j = 0;
    file = fopen("AdjMartix.txt","r");
    while((ch = fgetc(file)) != EOF)
    {
        if(ch == '\n')
        {
            i++;
            j = 0;
            continue;
        }
        if(ch != ' ')
        {
            data = ch - '0';
            if(data != 0)
            {
                graph->Ne++;
            }
            graph->G[i][j] = data;
            j++;
        }
    }
    fclose(file);
}

void init()
{
    for(int i = 0;i < MAX;i++)
    {
        visited[i] = 0;
        dist[i] = INFINITY;
    }
}

int findmin(int n)
{
    int min = INFINITY,minindex = -1;
    for(int i = 0;i < n;i++)
    {
        if(dist[i] < min && !visited[i])
        {
            min = dist[i];
            minindex = i;
        }
    }
    return minindex;
}

void Dijkstra(MGraph graph,int start)
{
    init(); //初始化访问数组和距离数组
    dist[start] = 0;
    for(int i = 0;i < graph->Nv;i++)
    {
        int u = findmin(graph->Nv);
        if(u == -1) break;
        visited[u] = 1;
        for(int v = 0;v < graph->Nv;v++)
        {
            if(!visited[v] && graph->G[u][v] != 0 && dist[u] + graph->G[u][v] < dist[v])
                dist[v] = dist[u] + graph->G[u][v];
        }
    }
    return;
}


void print(MGraph graph)
{
    printf("顶点V0到各顶点的最短距离：\n");
    for(int i = 0;i < graph->Nv;i++)
    {
        printf("V0到V%d的最短距离为：%d\n",i,dist[i]);
    }
}
int main()
{
    MGraph graph;
    graph = build();
    Dijkstra(graph,0);
    print(graph);
}
