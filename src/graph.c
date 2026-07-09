#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Vertex *find_vertex(const Graph *graph, const char *spot_name) {
    for (Vertex *cur = graph->head; cur; cur = cur->next) {
        if (strcmp(cur->name, spot_name) == 0) {
            return cur;
        }
    }
    return NULL;
}

Graph *create_graph(void) {
    Graph *graph = (Graph *)malloc(sizeof(Graph));
    if (!graph) {
        return NULL;
    }
    graph->head = NULL;
    graph->vertex_count = 0;
    return graph;
}

bool add_spot(Graph *graph, const char *spot_name) {
    if (!graph || !spot_name || find_vertex(graph, spot_name)) {
        return false;
    }

    Vertex *vertex = (Vertex *)malloc(sizeof(Vertex));
    if (!vertex) {
        return false;
    }
    vertex->name = strdup(spot_name);
    if (!vertex->name) {
        free(vertex);
        return false;
    }
    vertex->adj_list = NULL;
    vertex->next = NULL;

    if (!graph->head) {
        graph->head = vertex;
    } else {
        Vertex *tail = graph->head;
        while (tail->next) {
            tail = tail->next;
        }
        tail->next = vertex;
    }
    graph->vertex_count++;
    return true;
}

static AdjNode *create_adj_node(int vertex_index, int weight) {
    AdjNode *node = (AdjNode *)malloc(sizeof(AdjNode));
    if (!node) {
        return NULL;
    }
    node->vertex_index = vertex_index;
    node->weight = weight;
    node->next = NULL;
    return node;
}

static int index_of_vertex(const Graph *graph, const Vertex *vertex) {
    int index = 0;
    for (Vertex *cur = graph->head; cur; cur = cur->next, index++) {
        if (cur == vertex) {
            return index;
        }
    }
    return -1;
}

bool add_path(Graph *graph, const char *source, const char *destination, int weight) {
    if (!graph || !source || !destination || source[0] == '\0' || destination[0] == '\0' || weight < 0) {
        return false;
    }

    Vertex *src = find_vertex(graph, source);
    Vertex *dst = find_vertex(graph, destination);
    if (!src || !dst) {
        return false;
    }

    int dst_index = index_of_vertex(graph, dst);
    if (dst_index < 0) {
        return false;
    }

    AdjNode *node = create_adj_node(dst_index, weight);
    if (!node) {
        return false;
    }

    if (!src->adj_list) {
        src->adj_list = node;
    } else {
        AdjNode *tail = src->adj_list;
        while (tail->next) {
            tail = tail->next;
        }
        tail->next = node;
    }
    return true;
}

void display_graph(const Graph *graph) {
    if (!graph) {
        return;
    }
    printf("景区图 (%d 个景点):\n", graph->vertex_count);
    int index = 0;
    for (Vertex *cur = graph->head; cur; cur = cur->next, index++) {
        printf("%d. %s ->", index + 1, cur->name);
        for (AdjNode *edge = cur->adj_list; edge; edge = edge->next) {
            Vertex *target = graph->head;
            int target_idx = edge->vertex_index;
            for (int i = 0; i < target_idx && target; i++) {
                target = target->next;
            }
            if (target) {
                printf(" [%s, %d]", target->name, edge->weight);
            }
        }
        printf("\n");
    }
}

void display_spot_list(const Graph *graph) {
    if (!graph) {
        return;
    }
    printf("景点链表:\n");
    int index = 1;
    for (Vertex *cur = graph->head; cur; cur = cur->next, index++) {
        printf("%d. %s\n", index, cur->name);
    }
}

void destroy_graph(Graph *graph) {
    if (!graph) {
        return;
    }
    Vertex *vertex = graph->head;
    while (vertex) {
        Vertex *next_vertex = vertex->next;
        free(vertex->name);
        AdjNode *edge = vertex->adj_list;
        while (edge) {
            AdjNode *next_edge = edge->next;
            free(edge);
            edge = next_edge;
        }
        free(vertex);
        vertex = next_vertex;
    }
    free(graph);
}
