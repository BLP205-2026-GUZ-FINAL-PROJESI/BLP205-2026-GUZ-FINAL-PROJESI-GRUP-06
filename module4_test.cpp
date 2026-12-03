#include "module4_graph.h"
#include <iostream>

using namespace std;

int main() {
    // Kampus graf nesnesini olustur (kurucu otomatik matrisi ve yollari kurar).
    CampusGraph kampus;

    // Komsluk matrisini ekrana tablo halinde yazdir.
    kampus.printAdjacencyMatrix();

    kampus.bfs(0);
    kampus.dfs(0);
kampus.dijkstraShortestPath(0, 5);
    return 0;
}