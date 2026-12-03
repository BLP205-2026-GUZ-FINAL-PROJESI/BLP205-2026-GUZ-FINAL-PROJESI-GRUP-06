#include "module4_graph.h"
#include <iostream>
#include <iomanip>

using namespace std;

// Kurucu fonksiyon: Kampus birimlerini isimlendirir, matrisi sifirlar
// ve varsayilan kampus yurume mesafelerini (dakika/metre) tanimlar.
CampusGraph::CampusGraph() {
    nodeCount = MAX_NODES;

    // 0'dan 5'e kadar kampus birim adlari (ASCII karakterlerle).
    names[0] = "Merkez Kutuphane";
    names[1] = "MYO Bilgisayar Lab";
    names[2] = "Muhendislik Binasi";
    names[3] = "Ogrenci Isleri";
    names[4] = "Yemekhane - Sosyal";
    names[5] = "Konferans Salonu";

    // Baslangicta tum hucreleri 0 yap (0 = dogrudan baglanti yok).
    for (int i = 0; i < nodeCount; i++) {
        for (int j = 0; j < nodeCount; j++) {
            adjMatrix[i][j] = 0;
        }
    }

    // Ornek kampus baglantilari (cift yonlu yurume mesafeleri).
    addEdge(0, 1, 4, true); // Merkez Kutuphane <-> MYO Bilgisayar Lab: 4
    addEdge(0, 3, 6, true); // Merkez Kutuphane <-> Ogrenci Isleri: 6
    addEdge(1, 2, 5, true); // MYO Bilgisayar Lab <-> Muhendislik Binasi: 5
    addEdge(1, 4, 8, true); // MYO Bilgisayar Lab <-> Yemekhane - Sosyal: 8
    addEdge(2, 5, 7, true); // Muhendislik Binasi <-> Konferans Salonu: 7
    addEdge(3, 4, 3, true); // Ogrenci Isleri <-> Yemekhane - Sosyal: 3
    addEdge(4, 5, 5, true); // Yemekhane - Sosyal <-> Konferans Salonu: 5
}

// Dugum numarasinin gecerli aralikta olup olmadigini doner.
bool CampusGraph::isValidNode(int node) const {
    return (node >= 0 && node < nodeCount);
}

// u dugumunden v dugumune weight agirliginda kenar ekler.
void CampusGraph::addEdge(int u, int v, int weight, bool bidirectional) {
    // Gecersiz dugum veya sifir/negatif mesafe girilirse islem yapma.
    if (!isValidNode(u) || !isValidNode(v) || weight <= 0) {
        return;
    }

    // u -> v yonundeki mesafeyi yaz.
    adjMatrix[u][v] = weight;

    // Cift yonlu ise v -> u yonune de ayni mesafeyi yaz.
    if (bidirectional) {
        adjMatrix[v][u] = weight;
    }
}

// 2 boyutlu komsuluk matrisini okunakli bir tablo olarak konsola yazar.
void CampusGraph::printAdjacencyMatrix() const {
    cout << "\n=== KAMPUS KOMSULUK MATRISI (Mesafe Tablosu) ===\n";
    cout << "Not: 0 degeri dogrudan baglanti olmadigini gosterir.\n\n";

    // Once dugum indeksleri ve birim isimlerini rehber olarak yazdir.
    cout << "Birim Listesi:\n";
    for (int i = 0; i < nodeCount; i++) {
        cout << "  [" << i << "] " << names[i] << "\n";
    }
    cout << "\n";

    // Tablo ust basligi: sol sutun etiketine bosluk birak, sonra [0]..[5] yaz.
    cout << setw(6) << " ";
    for (int j = 0; j < nodeCount; j++) {
        cout << setw(5) << ("[" + to_string(j) + "]");
    }
    cout << "\n";

    // Ayirici cizgi.
    cout << "      " << string(nodeCount * 5, '-') << "\n";

    // Her satir bir baslangic dugumunu, her sutun hedef dugumu temsil eder.
    for (int i = 0; i < nodeCount; i++) {
        cout << setw(4) << ("[" + to_string(i) + "]") << " |";
        for (int j = 0; j < nodeCount; j++) {
            cout << setw(5) << adjMatrix[i][j];
        }
        cout << "\n";
    }
    cout << "\n";
}
#include <queue>

void CampusGraph::bfs(int startNode) const {
    if (startNode < 0 || startNode >= nodeCount) {
        cout << "Hata: Gecersiz baslangic dugumu!" << endl;
        return;
    }

    bool* visited = new bool[nodeCount];
    for (int i = 0; i < nodeCount; i++) {
        visited[i] = false;
    }

    queue<int> q;
    visited[startNode] = true;
    q.push(startNode);

    cout << "\n--- BFS Gezintisi (Baslangic: [" << startNode << "] " << names[startNode] << ") ---" << endl;
    cout << "Ziyaret sirasi: ";

    bool first = true;
    while (!q.empty()) {
        int current = q.front();
        q.pop();

        if (!first) {
            cout << " -> ";
        }
        cout << "[" << current << "] " << names[current];
        first = false;

        for (int next = 0; next < nodeCount; next++) {
            if (adjMatrix[current][next] > 0 && !visited[next]) {
                visited[next] = true;
                q.push(next);
            }
        }
    }
    cout << endl;

    delete[] visited;
}

static void dfsRecursive(int current, int nodeCount, const int adjMatrix[][MAX_NODES],
                         const string names[], bool* visited, bool& first) {
    visited[current] = true;

    if (!first) {
        cout << " -> ";
    }
    cout << "[" << current << "] " << names[current];
    first = false;

    for (int next = 0; next < nodeCount; next++) {
        if (adjMatrix[current][next] > 0 && !visited[next]) {
            dfsRecursive(next, nodeCount, adjMatrix, names, visited, first);
        }
    }
}

void CampusGraph::dfs(int startNode) const {
    if (startNode < 0 || startNode >= nodeCount) {
        cout << "Hata: Gecersiz baslangic dugumu!" << endl;
        return;
    }

    bool* visited = new bool[nodeCount];
    for (int i = 0; i < nodeCount; i++) {
        visited[i] = false;
    }

    cout << "\n--- DFS Gezintisi (Baslangic: [" << startNode << "] " << names[startNode] << ") ---" << endl;
    cout << "Ziyaret sirasi: ";

    bool first = true;
    dfsRecursive(startNode, nodeCount, adjMatrix, names, visited, first);
    cout << endl;

    delete[] visited;
}
#include <limits>

void CampusGraph::dijkstraShortestPath(int startNode, int endNode) const {
    if (startNode < 0 || startNode >= nodeCount || endNode < 0 || endNode >= nodeCount) {
        cout << "Hata: Gecersiz baslangic veya hedef dugumu!" << endl;
        return;
    }

    const int INF = numeric_limits<int>::max();

    int* dist = new int[nodeCount];
    bool* visited = new bool[nodeCount];
    int* parent = new int[nodeCount];

    for (int i = 0; i < nodeCount; i++) {
        dist[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }

    dist[startNode] = 0;

    for (int count = 0; count < nodeCount - 1; count++) {
        int u = -1;
        int minDist = INF;

        for (int v = 0; v < nodeCount; v++) {
            if (!visited[v] && dist[v] < minDist) {
                minDist = dist[v];
                u = v;
            }
        }

        if (u == -1 || u == endNode) {
            break;
        }

        visited[u] = true;

        for (int v = 0; v < nodeCount; v++) {
            if (!visited[v] && adjMatrix[u][v] > 0 && dist[u] != INF) {
                int newDist = dist[u] + adjMatrix[u][v];
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    parent[v] = u;
                }
            }
        }
    }

    cout << "\n--- Dijkstra En Kisa Yol: [" << startNode << "] " << names[startNode]
         << " -> [" << endNode << "] " << names[endNode] << " ---" << endl;

    if (dist[endNode] == INF) {
        cout << "Hedefe ulasan bir yol bulunamadi." << endl;
    } else {
        int* path = new int[nodeCount];
        int pathLen = 0;
        for (int curr = endNode; curr != -1; curr = parent[curr]) {
            path[pathLen++] = curr;
        }

        cout << "En kisa mesafe/sure: " << dist[endNode] << endl;
        cout << "Guzergah: ";
        for (int i = pathLen - 1; i >= 0; i--) {
            cout << "[" << path[i] << "] " << names[path[i]];
            if (i > 0) {
                cout << " -> ";
            }
        }
        cout << endl;

        delete[] path;
    }

    delete[] dist;
    delete[] visited;
    delete[] parent;
}