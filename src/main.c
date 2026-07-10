#include "graph.h"
#include <stdio.h>
#include <locale.h>

#ifdef _WIN32
#include <windows.h>
#endif

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    setlocale(LC_ALL, ".UTF8");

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

    printf("\n按 Enter 键退出...");
    getchar();
    return 0;
}