#include "module4_graph.h"
#include <iostream>
#include <iomanip>
#include <queue>
#include <limits>

using namespace std;

// Yardimci fonksiyon: Kullanicidan guvenli bir tamsayi okur.
// Harf/metin gibi hatali girislerde akisi kirmadan temizler.
static bool readSafeInt(int& value) {
    if (cin >> value) {
        return true;
    }
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return false;
}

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

// Kampus birimlerini (0..nodeCount-1) indeksleriyle birlikte listeler.
void CampusGraph::printCampusNodes() const {
    cout << "\nKampus Birimleri:\n";
    for (int i = 0; i < nodeCount; i++) {
        cout << "  [" << i << "] " << names[i] << "\n";
    }
}

// 2 boyutlu komsuluk matrisini okunakli bir tablo olarak konsola yazar.
void CampusGraph::printAdjacencyMatrix() const {
    cout << "\n=== KAMPUS KOMSULUK MATRISI (Mesafe Tablosu) ===\n";
    cout << "Not: 0 degeri dogrudan baglanti olmadigini gosterir.\n\n";

    // Once dugum indeksleri ve birim isimlerini rehber olarak yazdir.
    printCampusNodes();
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

void CampusGraph::bfs(int startNode) const {
    if (!isValidNode(startNode)) {
        cout << "Hata: Gecersiz baslangic dugumu! (0-" << (nodeCount - 1) << " araliginda bir deger girin)\n";
        return;
    }

    bool* visited = new bool[nodeCount];
    for (int i = 0; i < nodeCount; i++) {
        visited[i] = false;
    }

    queue<int> q;
    visited[startNode] = true;
    q.push(startNode);

    cout << "\n--- BFS Gezintisi (Baslangic: [" << startNode << "] " << names[startNode] << ") ---\n";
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
    cout << "\n";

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
    if (!isValidNode(startNode)) {
        cout << "Hata: Gecersiz baslangic dugumu! (0-" << (nodeCount - 1) << " araliginda bir deger girin)\n";
        return;
    }

    bool* visited = new bool[nodeCount];
    for (int i = 0; i < nodeCount; i++) {
        visited[i] = false;
    }

    cout << "\n--- DFS Gezintisi (Baslangic: [" << startNode << "] " << names[startNode] << ") ---\n";
    cout << "Ziyaret sirasi: ";

    bool first = true;
    dfsRecursive(startNode, nodeCount, adjMatrix, names, visited, first);
    cout << "\n";

    delete[] visited;
}

void CampusGraph::dijkstraShortestPath(int startNode, int endNode) const {
    if (!isValidNode(startNode) || !isValidNode(endNode)) {
        cout << "Hata: Gecersiz baslangic veya hedef dugumu! (0-" << (nodeCount - 1) << " araliginda bir deger girin)\n";
        return;
    }

    const int localInf = numeric_limits<int>::max();

    int* dist = new int[nodeCount];
    bool* visited = new bool[nodeCount];
    int* parent = new int[nodeCount];

    for (int i = 0; i < nodeCount; i++) {
        dist[i] = localInf;
        visited[i] = false;
        parent[i] = -1;
    }

    dist[startNode] = 0;

    for (int count = 0; count < nodeCount - 1; count++) {
        int u = -1;
        int minDist = localInf;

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
            if (!visited[v] && adjMatrix[u][v] > 0 && dist[u] != localInf) {
                int newDist = dist[u] + adjMatrix[u][v];
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    parent[v] = u;
                }
            }
        }
    }

    cout << "\n--- Dijkstra En Kisa Yol: [" << startNode << "] " << names[startNode]
         << " -> [" << endNode << "] " << names[endNode] << " ---\n";

    if (dist[endNode] == localInf) {
        cout << "Hedefe ulasan bir yol bulunamadi.\n";
    } else {
        int* path = new int[nodeCount];
        int pathLen = 0;
        for (int curr = endNode; curr != -1; curr = parent[curr]) {
            path[pathLen++] = curr;
        }

        cout << "En kisa mesafe/sure: " << dist[endNode] << "\n";
        cout << "Guzergah: ";
        for (int i = pathLen - 1; i >= 0; i--) {
            cout << "[" << path[i] << "] " << names[path[i]];
            if (i > 0) {
                cout << " -> ";
            }
        }
        cout << "\n";

        delete[] path;
    }

    delete[] dist;
    delete[] visited;
    delete[] parent;
}

// Modul 4 alt menusunu calistirir ve 0 secildiginde ana menuye doner.
void runModule4Menu(CampusGraph& graph) {
    int choice = -1;

    while (true) {
        cout << "\n================ MODUL 4: KAMPUS ROTA ANALIZI ================\n";
        cout << "1. Komsuluk Matrisini Goruntule (2D Tablo)\n";
        cout << "2. BFS (Genislik Oncelikli Arama) Gezinmesi\n";
        cout << "3. DFS (Derinlik Oncelikli Arama) Gezinmesi\n";
        cout << "4. En Kisa Rota ve Mesafe Bul (Dijkstra)\n";
        cout << "0. Ana Menuye Don\n";
        cout << "Seciminiz: ";

        if (!readSafeInt(choice)) {
            cout << "[HATA] Gecersiz giris! Lutfen 0 ile 4 arasinda bir sayi girin.\n";
            continue;
        }

        if (choice == 0) {
            cout << "Ana menuye donuluyor...\n";
            break;
        }

        switch (choice) {
            case 1:
                graph.printAdjacencyMatrix();
                break;

            case 2: {
                int startNode = -1;
                graph.printCampusNodes();
                cout << "Baslangic bina numarasi (0-" << (graph.nodeCount - 1) << "): ";
                if (!readSafeInt(startNode)) {
                    cout << "[HATA] Gecersiz bina numarasi girisi!\n";
                    break;
                }
                graph.bfs(startNode);
                break;
            }

            case 3: {
                int startNode = -1;
                graph.printCampusNodes();
                cout << "Baslangic bina numarasi (0-" << (graph.nodeCount - 1) << "): ";
                if (!readSafeInt(startNode)) {
                    cout << "[HATA] Gecersiz bina numarasi girisi!\n";
                    break;
                }
                graph.dfs(startNode);
                break;
            }

            case 4: {
                int startNode = -1;
                int endNode = -1;
                graph.printCampusNodes();
                cout << "Baslangic bina numarasi (0-" << (graph.nodeCount - 1) << "): ";
                if (!readSafeInt(startNode)) {
                    cout << "[HATA] Gecersiz baslangic bina numarasi girisi!\n";
                    break;
                }
                cout << "Hedef bina numarasi (0-" << (graph.nodeCount - 1) << "): ";
                if (!readSafeInt(endNode)) {
                    cout << "[HATA] Gecersiz hedef bina numarasi girisi!\n";
                    break;
                }
                graph.dijkstraShortestPath(startNode, endNode);
                break;
            }

            default:
                cout << "[HATA] Gecersiz menu secimi! Lutfen 0 ile 4 arasinda bir secim yapin.\n";
                break;
        }
    }
}