#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *storage_file = "scenic_graph.dat";

static void print_usage(const char *prog_name) {
    printf("使用方式:\n");
    printf("  %s             - 显示当前图\n", prog_name);
    printf("  %s init        - 初始化默认示例图\n", prog_name);
    printf("  %s add <景点名>... - 添加一个或多个景点并保存\n", prog_name);
    printf("  %s path <源景点> <目标景点> <权重> - 添加路径并保存\n", prog_name);
    printf("  %s list        - 显示当前景点列表\n", prog_name);
    printf("  %s show        - 显示当前景区图\n", prog_name);
}

static void setup_default_graph(Graph *graph) {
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
}

static Graph *open_graph(void) {
    Graph *graph = load_graph(storage_file);
    if (!graph) {
        graph = create_graph();
    }
    return graph;
}

int main(int argc, char *argv[]) {
    Graph *graph = open_graph();
    if (!graph) {
        fprintf(stderr, "无法创建或加载图。\n");
        return 1;
    }

    if (argc == 1) {
        display_spot_list(graph);
        printf("\n");
        display_graph(graph);
    } else if (argc == 2 && strcmp(argv[1], "init") == 0) {
        destroy_graph(graph);
        graph = create_graph();
        if (!graph) {
            fprintf(stderr, "无法初始化图。\n");
            return 1;
        }
        setup_default_graph(graph);
        if (!save_graph(graph, storage_file)) {
            fprintf(stderr, "无法保存图。\n");
        }
        display_graph(graph);
    } else if (argc >= 2 && strcmp(argv[1], "add") == 0) {
        if (argc == 2) {
            fprintf(stderr, "错误: 请指定要添加的景点名称。\n");
            print_usage(argv[0]);
            destroy_graph(graph);
            return 1;
        }

        for (int i = 2; i < argc; i++) {
            if (!add_spot(graph, argv[i])) {
                fprintf(stderr, "无法添加景点: %s\n", argv[i]);
            }
        }
        if (!save_graph(graph, storage_file)) {
            fprintf(stderr, "警告: 无法保存图。\n");
        }
        display_spot_list(graph);
    } else if (argc == 5 && strcmp(argv[1], "path") == 0) {
        if (!add_path(graph, argv[2], argv[3], atoi(argv[4]))) {
            fprintf(stderr, "无法添加路径: %s -> %s 权重 %s\n", argv[2], argv[3], argv[4]);
            destroy_graph(graph);
            return 1;
        }
        if (!save_graph(graph, storage_file)) {
            fprintf(stderr, "警告: 无法保存图。\n");
        }
        display_graph(graph);
    } else if (argc == 2 && strcmp(argv[1], "list") == 0) {
        display_spot_list(graph);
    } else if (argc == 2 && strcmp(argv[1], "show") == 0) {
        display_graph(graph);
    } else {
        fprintf(stderr, "无效命令。\n");
        print_usage(argv[0]);
        destroy_graph(graph);
        return 1;
    }

    destroy_graph(graph);
    return 0;
}
