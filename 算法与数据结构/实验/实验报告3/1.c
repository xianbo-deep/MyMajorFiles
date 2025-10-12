#include<stdio.h>
#include<stdlib.h>
#define MAX 100

int *visit;

//边
struct Node {
    int v1, v2;
    int weight;
};

typedef struct Node *Edge;

//邻接点
struct AdjNode {
    int Adjn;
    int weight;
    struct AdjNode *next;
};

typedef struct AdjNode *ANode;

//邻接表头结点定义
typedef struct Vnode {
    char data;
    ANode FirstEdge;
} AdjList[MAX];

//定义图结点
struct Gnode {
    AdjList G;
    int Nv; //顶点数
    int Ne; //边数
};

typedef struct Gnode *LGraph;

//初始化图
LGraph creat(int n) {
    int v;
    LGraph graph;
    graph = (LGraph)malloc(sizeof(struct Gnode));
    graph->Nv = n;
    graph->Ne = 0;
    for (v = 0; v < graph->Nv; v++) {
        graph->G[v].FirstEdge = NULL;
    }
    return graph;
}

//插入边
void InsertEdge(LGraph graph, Edge E) {
    ANode newnode;
    newnode = (ANode)malloc(sizeof(struct AdjNode));
    newnode->Adjn = E->v2;
    newnode->weight = E->weight;
    newnode->next = graph->G[E->v1].FirstEdge;
    graph->G[E->v1].FirstEdge = newnode;
}

//建立图
LGraph build() {
    LGraph graph;
    Edge E;
    int v;
    int Nv, i;
    printf("请输入结点个数：");
    scanf("%d", &Nv);
    init(Nv);
    graph = creat(Nv);
    printf("请输入边数：");
    scanf("%d", &(graph->Ne));
    if ((graph->Ne) != 0) {
        E = (Edge)malloc(sizeof(struct Node));
        for (i = 0; i < graph->Ne; i++) {
            printf("请分别输入边起点，边终点，权重：");
            scanf("%d %d %d", &E->v1, &E->v2, &E->weight);
            InsertEdge(graph, E);
        }
    }
    getchar(); // 清除缓冲区换行符
    for (v = 0; v < graph->Nv; v++) {
        printf("请输入节点数据：");
        scanf("%c", &(graph->G[v].data));
        getchar(); // 清除缓冲区换行符
    }
    printf("\n图的邻接表表示如下：\n");
    for (v = 0; v < graph->Nv; v++) {
        printf("顶点 %c:", graph->G[v].data);
        ANode node = graph->G[v].FirstEdge;
        while (node) {
            printf(" -> %c(weight=%d)", graph->G[node->Adjn].data, node->weight);
            node = node->next;
        }
        printf("\n");
    }
    return graph;
}

// 初始化判断数组
void init(int n) {
    visit = (int *)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        visit[i] = 0;
    }
    return;
}


int main() {
    LGraph graph = build();
    return 0;
}
