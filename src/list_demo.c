#include "graph.h"
#include <stdio.h>

void runListGraphDemo(void) {
    Graph *g = create_graph();
    if (!g) {
        fprintf(stderr, "无法创建链表图示例。\n");
        return;
    }

    add_spot(g, "入口");
    add_spot(g, "观景台");
    add_spot(g, "湖边");
    add_spot(g, "古树");
    add_spot(g, "茶室");
    add_spot(g, "摩天轮");

    add_path(g, "入口", "观景台", 5);
    add_path(g, "入口", "湖边", 10);
    add_path(g, "入口", "摩天轮", 8);
    add_path(g, "观景台", "古树", 3);
    add_path(g, "湖边", "茶室", 4);
    add_path(g, "古树", "茶室", 2);

    printf("景点链表:\n");
    display_spot_list(g);
    printf("\n景区图 (%d 个景点):\n", g->vertex_count);
    display_graph(g);

    destroy_graph(g);
}
