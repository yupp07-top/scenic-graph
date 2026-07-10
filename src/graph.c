#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *duplicate_string(const char *src) {
    if (!src) {
        return NULL;
    }
    size_t len = strlen(src) + 1;
    char *copy = (char *)malloc(len);
    if (!copy) {
        return NULL;
    }
    return (char *)memcpy(copy, src, len);
}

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
    vertex->name = duplicate_string(spot_name);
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

static void strip_newline(char *line) {
    size_t len = strlen(line);
    if (len == 0) {
        return;
    }
    if (line[len - 1] == '\n') {
        line[len - 1] = '\0';
        len--;
    }
    if (len > 0 && line[len - 1] == '\r') {
        line[len - 1] = '\0';
    }
}

bool save_graph(const Graph *graph, const char *filename) {
    if (!graph || !filename) {
        return false;
    }

    FILE *fp = fopen(filename, "w");
    if (!fp) {
        return false;
    }

    fprintf(fp, "SCENIC_GRAPH\n");
    fprintf(fp, "VERTEX_COUNT %d\n", graph->vertex_count);

    for (Vertex *vertex = graph->head; vertex; vertex = vertex->next) {
        fprintf(fp, "%s\n", vertex->name);
    }

    int edge_count = 0;
    for (Vertex *vertex = graph->head; vertex; vertex = vertex->next) {
        for (AdjNode *edge = vertex->adj_list; edge; edge = edge->next) {
            edge_count++;
        }
    }
    fprintf(fp, "EDGE_COUNT %d\n", edge_count);

    for (Vertex *vertex = graph->head; vertex; vertex = vertex->next) {
        for (AdjNode *edge = vertex->adj_list; edge; edge = edge->next) {
            Vertex *target = graph->head;
            for (int i = 0; i < edge->vertex_index && target; i++) {
                target = target->next;
            }
            if (!target) {
                fclose(fp);
                return false;
            }
            fprintf(fp, "%s|%s|%d\n", vertex->name, target->name, edge->weight);
        }
    }

    fclose(fp);
    return true;
}

Graph *load_graph(const char *filename) {
    if (!filename) {
        return NULL;
    }

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        return NULL;
    }

    char line[256];
    if (!fgets(line, sizeof(line), fp)) {
        fclose(fp);
        return NULL;
    }
    strip_newline(line);
    if (strcmp(line, "SCENIC_GRAPH") != 0) {
        fclose(fp);
        return NULL;
    }

    if (!fgets(line, sizeof(line), fp)) {
        fclose(fp);
        return NULL;
    }
    strip_newline(line);

    int vertex_count = 0;
    if (sscanf(line, "VERTEX_COUNT %d", &vertex_count) != 1 || vertex_count < 0) {
        fclose(fp);
        return NULL;
    }

    Graph *graph = create_graph();
    if (!graph) {
        fclose(fp);
        return NULL;
    }

    for (int i = 0; i < vertex_count; i++) {
        if (!fgets(line, sizeof(line), fp)) {
            destroy_graph(graph);
            fclose(fp);
            return NULL;
        }
        strip_newline(line);
        if (!add_spot(graph, line)) {
            destroy_graph(graph);
            fclose(fp);
            return NULL;
        }
    }

    if (!fgets(line, sizeof(line), fp)) {
        destroy_graph(graph);
        fclose(fp);
        return NULL;
    }
    strip_newline(line);

    int edge_count = 0;
    if (sscanf(line, "EDGE_COUNT %d", &edge_count) != 1 || edge_count < 0) {
        destroy_graph(graph);
        fclose(fp);
        return NULL;
    }

    for (int i = 0; i < edge_count; i++) {
        if (!fgets(line, sizeof(line), fp)) {
            destroy_graph(graph);
            fclose(fp);
            return NULL;
        }
        strip_newline(line);
        char *src = strtok(line, "|");
        char *dst = strtok(NULL, "|");
        char *weight_str = strtok(NULL, "|");
        if (!src || !dst || !weight_str) {
            destroy_graph(graph);
            fclose(fp);
            return NULL;
        }
        int weight = atoi(weight_str);
        if (!add_path(graph, src, dst, weight)) {
            destroy_graph(graph);
            fclose(fp);
            return NULL;
        }
    }

    fclose(fp);
    return graph;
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
