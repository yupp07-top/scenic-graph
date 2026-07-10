#include "graph.h"
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif

/* 声明在 list_demo.c 中提供的函数 */
void runListGraphDemo(void);

static void runMatrixGraphDemo(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    MGraph scenic_map;
    CreateGraph(&scenic_map);

    AddVertex(&scenic_map, "天安门");
    AddVertex(&scenic_map, "故宫");
    AddVertex(&scenic_map, "北海公园");
    AddVertex(&scenic_map, "颐和园");
    AddVertex(&scenic_map, "长城");

    AddEdge(&scenic_map, 0, 1, 5);
    AddEdge(&scenic_map, 0, 2, 3);
    AddEdge(&scenic_map, 1, 3, 10);
    AddEdge(&scenic_map, 2, 3, 6);
    AddEdge(&scenic_map, 3, 4, 12);

    DisplayVertexList(&scenic_map);
    DisplayGraph(&scenic_map);
}

int main(void) {
    printf("===== 邻接表存储结构测试 =====\n");
    runListGraphDemo();

    printf("\n===== 邻接矩阵存储结构测试 =====\n");
    runMatrixGraphDemo();

    return 0;
}