#include "graph.h"
#include <stdio.h>

int main(void) {
    Graph *graph = create_graph();
    if (!graph) {
        fprintf(stderr, "无法创建图。\n");
        return 1;
    }

    add_spot(graph, "入口");
    add_spot(graph, "观景台");
    add_spot(graph, "湖边");
    add_spot(graph, "古树");
    add_spot(graph, "茶室");

    add_path(graph, "入口", "观景台", 5);
    add_path(graph, "入口", "湖边", 10);
    add_path(graph, "观景台", "古树", 3);
    add_path(graph, "湖边", "茶室", 4);
    add_path(graph, "古树", "茶室", 2);

    display_spot_list(graph);
    printf("\n");
    display_graph(graph);

    destroy_graph(graph);
    return 0;
}
