#include "graph.h"
#include <stdio.h>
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

void CreateGraph(MGraph *G) {
    if (!G) return;
    G->vexnum = 0;
    #include "graph.h"
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    /* Helper: duplicate a string */
    static char *duplicate_string(const char *src) {
        if (!src) return NULL;
        size_t len = strlen(src) + 1;
        char *copy = malloc(len);
        if (!copy) return NULL;
        memcpy(copy, src, len);
        return copy;
    }

    /* ===== Adjacency matrix implementation ===== */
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
        if (!G || !name || name[0] == '\0') return 0;
        if (G->vexnum >= MAX_VERTEX_NUM) return 0;
        strncpy(G->vexs[G->vexnum].name, name, sizeof(G->vexs[G->vexnum].name) - 1);
        G->vexs[G->vexnum].name[sizeof(G->vexs[G->vexnum].name) - 1] = '\0';
        G->vexnum++;
        return 1;
    }

    int AddEdge(MGraph *G, int v1, int v2, int weight) {
        if (!G) return 0;
        if (v1 < 0 || v1 >= G->vexnum || v2 < 0 || v2 >= G->vexnum) return 0;
        if (v1 == v2 || weight < 0) return 0;
        if (G->edges[v1][v2] == INF) G->edgenum++;
        G->edges[v1][v2] = weight;
        G->edges[v2][v1] = weight;
        return 1;
    }

    void DisplayGraph(const MGraph *G) {
        if (!G) return;
        printf("\n========== 景区邻接矩阵 ==========\n+");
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
        printf("\n========== 景点列表 ==========\n+");
        printf("序号\t名称\n");
        for (int i = 0; i < G->vexnum; ++i) {
            printf("%d\t%s\n", i, G->vexs[i].name);
        }
        printf("===============================\n");
    }

    /* ===== Adjacency list implementation ===== */
    Graph *create_graph(void) {
        Graph *graph = malloc(sizeof(Graph));
        if (!graph) return NULL;
        graph->head = NULL;
        graph->vertex_count = 0;
        return graph;
    }

    static Vertex *find_vertex(const Graph *graph, const char *name) {
        if (!graph || !name) return NULL;
        for (Vertex *v = graph->head; v; v = v->next) {
            if (strcmp(v->name, name) == 0) return v;
        }
        return NULL;
    }

    static int vertex_index(const Graph *graph, const Vertex *v) {
        int idx = 0;
        for (Vertex *cur = graph->head; cur; cur = cur->next, idx++) {
            if (cur == v) return idx;
        }
        return -1;
    }

    bool add_spot(Graph *graph, const char *spot_name) {
        if (!graph || !spot_name || spot_name[0] == '\0') return false;
        if (find_vertex(graph, spot_name)) return false; /* already exists */
        Vertex *vertex = malloc(sizeof(Vertex));
        if (!vertex) return false;
        vertex->name = duplicate_string(spot_name);
        if (!vertex->name) { free(vertex); return false; }
        vertex->adj_list = NULL;
        vertex->next = NULL;
        if (!graph->head) graph->head = vertex;
        else {
            Vertex *tail = graph->head;
            while (tail->next) tail = tail->next;
            tail->next = vertex;
        }
        graph->vertex_count++;
        return true;
    }

    bool add_path(Graph *graph, const char *source, const char *destination, int weight) {
        if (!graph || !source || !destination || weight < 0) return false;
        Vertex *src = find_vertex(graph, source);
        Vertex *dst = find_vertex(graph, destination);
        if (!src || !dst) return false;
        int dst_idx = vertex_index(graph, dst);
        if (dst_idx < 0) return false;
        AdjNode *node = malloc(sizeof(AdjNode));
        if (!node) return false;
        node->vertex_index = dst_idx;
        node->weight = weight;
        node->next = NULL;
        if (!src->adj_list) src->adj_list = node;
        else {
            AdjNode *t = src->adj_list;
            while (t->next) t = t->next;
            t->next = node;
        }
        return true;
    }

    void display_spot_list(const Graph *graph) {
        if (!graph) return;
        printf("景点链表:\n");
        int idx = 1;
        for (Vertex *v = graph->head; v; v = v->next, idx++) {
            printf("%d. %s\n", idx, v->name);
        }
    }

    void display_graph(const Graph *graph) {
        if (!graph) return;
        printf("\n========== 景区邻接表 ==========\n+");
        int idx = 0;
        for (Vertex *v = graph->head; v; v = v->next, idx++) {
            printf("%s:", v->name);
            for (AdjNode *e = v->adj_list; e; e = e->next) {
                /* find target name by index */
                Vertex *t = graph->head;
                for (int i = 0; i < e->vertex_index && t; i++) t = t->next;
                const char *tname = t ? t->name : "?";
                printf(" -> %s(%d)", tname, e->weight);
            }
            printf("\n");
        }
        printf("===================================\n");
    }

    static void strip_newline(char *line) {
        size_t len = strlen(line);
        if (len == 0) return;
        if (line[len - 1] == '\n') { line[len - 1] = '\0'; len--; }
        if (len > 0 && line[len - 1] == '\r') { line[len - 1] = '\0'; }
    }

    bool save_graph(const Graph *graph, const char *filename) {
        if (!graph || !filename) return false;
        FILE *fp = fopen(filename, "w");
        if (!fp) return false;
        fprintf(fp, "SCENIC_GRAPH\n");
        fprintf(fp, "VERTEX_COUNT %d\n", graph->vertex_count);
        for (Vertex *v = graph->head; v; v = v->next) fprintf(fp, "%s\n", v->name);
        int edge_count = 0;
        for (Vertex *v = graph->head; v; v = v->next) for (AdjNode *e = v->adj_list; e; e = e->next) edge_count++;
        fprintf(fp, "EDGE_COUNT %d\n", edge_count);
        for (Vertex *v = graph->head; v; v = v->next) {
            for (AdjNode *e = v->adj_list; e; e = e->next) {
                Vertex *t = graph->head;
                for (int i = 0; i < e->vertex_index && t; i++) t = t->next;
                if (!t) { fclose(fp); return false; }
                fprintf(fp, "%s|%s|%d\n", v->name, t->name, e->weight);
            }
        }
        fclose(fp);
        return true;
    }

    Graph *load_graph(const char *filename) {
        if (!filename) return NULL;
        FILE *fp = fopen(filename, "r");
        if (!fp) return NULL;
        char line[256];
        if (!fgets(line, sizeof(line), fp)) { fclose(fp); return NULL; }
        strip_newline(line);
        if (strcmp(line, "SCENIC_GRAPH") != 0) { fclose(fp); return NULL; }
        if (!fgets(line, sizeof(line), fp)) { fclose(fp); return NULL; }
        strip_newline(line);
        int vertex_count = 0;
        if (sscanf(line, "VERTEX_COUNT %d", &vertex_count) != 1 || vertex_count < 0) { fclose(fp); return NULL; }
        Graph *graph = create_graph();
        if (!graph) { fclose(fp); return NULL; }
        for (int i = 0; i < vertex_count; i++) {
            if (!fgets(line, sizeof(line), fp)) { destroy_graph(graph); fclose(fp); return NULL; }
            strip_newline(line);
            if (!add_spot(graph, line)) { destroy_graph(graph); fclose(fp); return NULL; }
        }
        if (!fgets(line, sizeof(line), fp)) { destroy_graph(graph); fclose(fp); return NULL; }
        strip_newline(line);
        int edge_count = 0;
        if (sscanf(line, "EDGE_COUNT %d", &edge_count) != 1 || edge_count < 0) { destroy_graph(graph); fclose(fp); return NULL; }
        for (int i = 0; i < edge_count; i++) {
            if (!fgets(line, sizeof(line), fp)) { destroy_graph(graph); fclose(fp); return NULL; }
            strip_newline(line);
            char *s = strtok(line, "|");
            char *d = strtok(NULL, "|");
            char *w = strtok(NULL, "|");
            if (!s || !d || !w) { destroy_graph(graph); fclose(fp); return NULL; }
            int weight = atoi(w);
            if (!add_path(graph, s, d, weight)) { destroy_graph(graph); fclose(fp); return NULL; }
        }
        fclose(fp);
        return graph;
    }

    void destroy_graph(Graph *graph) {
        if (!graph) return;
        for (Vertex *v = graph->head; v; ) {
            Vertex *next_v = v->next;
            free(v->name);
            for (AdjNode *e = v->adj_list; e; ) {
                AdjNode *ne = e->next;
                free(e);
                e = ne;
            }
            free(v);
            v = next_v;
        }
        free(graph);
    }
