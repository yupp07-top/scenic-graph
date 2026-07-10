#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

#define MAX_VERTEX_NUM 20
#define INF 9999

typedef struct {
    char name[50];
} VertexType;

/* Adjacency matrix representation */
typedef struct {
    VertexType vexs[MAX_VERTEX_NUM];
    int edges[MAX_VERTEX_NUM][MAX_VERTEX_NUM];
    int vexnum;
    int edgenum;
} MGraph;

/* Adjacency list representation */
typedef struct AdjNode {
    int vertex_index;
    int weight;
    struct AdjNode *next;
} AdjNode;

typedef struct Vertex {
    char *name;
    AdjNode *adj_list;
    struct Vertex *next;
} Vertex;

typedef struct Graph {
    Vertex *head;
    int vertex_count;
} Graph;

/* Matrix API */
void CreateGraph(MGraph *G);
int AddVertex(MGraph *G, const char *name);
int AddEdge(MGraph *G, int v1, int v2, int weight);
void DisplayGraph(const MGraph *G);
void DisplayVertexList(const MGraph *G);

/* List API */
Graph *create_graph(void);
bool add_spot(Graph *graph, const char *spot_name);
bool add_path(Graph *graph, const char *source, const char *destination, int weight);
void display_graph(const Graph *graph);
void display_spot_list(const Graph *graph);
bool save_graph(const Graph *graph, const char *filename);
Graph *load_graph(const char *filename);
void destroy_graph(Graph *graph);

#endif // GRAPH_H