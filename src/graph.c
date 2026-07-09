#include "graph.h"
#include <stdio.h>
#include <string.h>

void CreateGraph(MGraph *G) {
    if (!G) return;
    G->vexnum = 0;
    G->edgenum = 0;
    for (int i = 0; i < MAX_VERTEX_NUM; ++i) {
        for (int j = 0; j < MAX_VERTEX_NUM; ++j) {
            G->edges[i][j] = (i == j) ? 0 : INF;
        }
    }
}

int AddVertex(MGraph *G, const char *name) {
    if (!G || !name || name[0] == '\0') {
        return 0;
    }
    if (G->vexnum >= MAX_VERTEX_NUM) {
        return 0;
    }
    strncpy(G->vexs[G->vexnum].name, name, sizeof(G->vexs[G->vexnum].name) - 1);
    G->vexs[G->vexnum].name[sizeof(G->vexs[G->vexnum].name) - 1] = '\0';
    G->vexnum++;
    return 1;
}

int AddEdge(MGraph *G, int v1, int v2, int weight) {
    if (!G) {
        return 0;
    }
    if (v1 < 0 || v1 >= G->vexnum || v2 < 0 || v2 >= G->vexnum) {
        return 0;
    }
    if (v1 == v2 || weight < 0) {
        return 0;
    }
    if (G->edges[v1][v2] == INF) {
        G->edgenum++;
    }
    G->edges[v1][v2] = weight;
    G->edges[v2][v1] = weight;
    return 1;
}

void DisplayGraph(const MGraph *G) {
    if (!G) return;
    printf("\n========== 景区邻接矩阵 ==========\n");
    printf("          ");
    for (int i = 0; i < G->vexnum; ++i) {
        printf("%-12s", G->vexs[i].name);
    }
    printf("\n");

    for (int i = 0; i < G->vexnum; ++i) {
        printf("%-10s", G->vexs[i].name);
        for (int j = 0; j < G->vexnum; ++j) {
            if (G->edges[i][j] == INF) {
                printf("%-12s", "-");
            } else {
                printf("%-12d", G->edges[i][j]);
            }
        }
        printf("\n");
    }
    printf("===================================\n");
}

void DisplayVertexList(const MGraph *G) {
    if (!G) return;
    printf("\n========== 景点列表 ==========\n");
    printf("序号\t名称\n");
    for (int i = 0; i < G->vexnum; ++i) {
        printf("%d\t%s\n", i, G->vexs[i].name);
    }
    printf("===============================\n");
}