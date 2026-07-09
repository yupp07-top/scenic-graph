#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

#define MAX_SPOT_NAME 64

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

Graph *create_graph(void);
bool add_spot(Graph *graph, const char *spot_name);
bool add_path(Graph *graph, const char *source, const char *destination, int weight);
void display_graph(const Graph *graph);
void display_spot_list(const Graph *graph);
bool save_graph(const Graph *graph, const char *filename);
Graph *load_graph(const char *filename);
void destroy_graph(Graph *graph);

#endif // GRAPH_H
