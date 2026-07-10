#ifndef GRAPH_H
#define GRAPH_H

#define MAX_VERTEX_NUM 20
#define INF 9999

typedef struct {
    char name[50];
} VertexType;

typedef struct {
    VertexType vexs[MAX_VERTEX_NUM];
    int edges[MAX_VERTEX_NUM][MAX_VERTEX_NUM];
    int vexnum;
    int edgenum;
} MGraph;

void CreateGraph(MGraph *G);
int AddVertex(MGraph *G, const char *name);
int AddEdge(MGraph *G, int v1, int v2, int weight);
void DisplayGraph(const MGraph *G);
void DisplayVertexList(const MGraph *G);

#endif /* GRAPH_H */