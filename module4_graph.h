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
    std::string names[MAX_NODES];          // Her dugumun kampus birimi adi
    int adjMatrix[MAX_NODES][MAX_NODES]; // 2 boyutlu komsuluk matrisi (agirliklar)

    // Kurucu fonksiyon (constructor): Baslangic degerlerini atar ve ornek kampus yollarini yukler.
    CampusGraph();

    // Iki dugum arasina mesafe (kenar) ekler.
    // bidirectional = true ise cift yonlu yol ekler.
    void addEdge(int u, int v, int weight, bool bidirectional = true);

    // Girilen dugum indeksinin gecerli (0 ile nodeCount - 1 arasi) olup olmadigini kontrol eder.
    bool isValidNode(int node) const;

    // Kampus birimlerini (0..nodeCount-1) indeksleriyle birlikte ekrana listeler.
    void printCampusNodes() const;

    // Komsuluk matrisini ekrana tablo halinde yazdirir.
    void printAdjacencyMatrix() const;

    // Secilen baslangic dugumunden Genislik Oncelikli Arama (BFS) yapar.
    void bfs(int startNode) const;

    // Secilen baslangic dugumunden Derinlik Oncelikli Arama (DFS) yapar.
    void dfs(int startNode) const;

    // Baslangic ve hedef dugum arasindaki en kisa mesafeyi ve rotayi Dijkstra ile bulur.
    void dijkstraShortestPath(int startNode, int endNode) const;
};

// Modul 4 alt menusunu calistirir ve 0 secildiginde ana menuye doner.
void runModule4Menu(CampusGraph& graph);

#endif // MODULE4_GRAPH_H