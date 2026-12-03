// Header guard: Bu dosyanin ayni derlemede birden fazla kez dahil edilmesini onler.
#ifndef MODULE4_GRAPH_H
#define MODULE4_GRAPH_H

#include <string>

// Kampusteki toplam birim (dugum) sayisi.
const int MAX_NODES = 6;

// Ulasilamayan mesafeler ve Dijkstra baslangic degeri icin buyuk bir sayi.
const int INF = 1000000000;

// Kampus grafini temsil eden ana yapi (struct).
struct CampusGraph {
    int nodeCount;                         // Toplam dugum sayisi (6)
    std::string names[MAX_NODES];            // Her dugumun kampus birimi adi
    int adjMatrix[MAX_NODES][MAX_NODES];   // 2 boyutlu komsuluk matrisi (agirliklar)

    // Kurucu fonksiyon (constructor): Baslangic degerlerini atar.
    CampusGraph();


    // Iki dugum arasina mesafe (kenar) ekler.
    // bidirectional = true ise cift yonlu (yonsuz) yol ekler.
    void addEdge(int u, int v, int weight, bool bidirectional = true);

    // Girilen dugum indeksinin gecerli (0 ile nodeCount - 1 arasi) olup olmadigini kontrol eder.
    bool isValidNode(int node) const;

    // Komsluk matrisini ekrana tablo halinde yazdirir.
    void printAdjacencyMatrix() const;
    void bfs(int startNode) const;
    void dfs(int startNode) const;
    void dijkstraShortestPath(int startNode, int endNode) const;
};

#endif // MODULE4_GRAPH_H