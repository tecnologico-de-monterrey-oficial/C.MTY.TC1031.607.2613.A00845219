#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include "HashTable.h"
#include "Graph.h"

using namespace std;

void check(bool condition, const string& testName) {
    if (condition) {
        cout << "[OK] " << testName << endl;
    } else {
        cout << "[NO] " << testName << endl;
    }
}

void testHashTable() {
    cout << "=== Pruebas HashTable ===" << endl;
    HashTable ht;

    // Insertamos 8 elementos: 8 / 11 = 0.727 <= 0.75 (sin rehash)
    for (int i = 0; i < 8; i++) {
        ht.insert("ciudad" + to_string(i), i);
    }
    HashStats s1 = ht.getStats();
    check(s1.m == 11 && s1.n == 8 && s1.rehashes == 0, "Sin rehash con 8/11 elementos");

    // 9o elemento: 9 / 11 = 0.818 > 0.75 -> rehash al primer primo >= 22 (m = 23)
    ht.insert("ciudad8", 8);
    HashStats s2 = ht.getStats();
    check(s2.m == 23 && s2.n == 9 && s2.rehashes == 1, "Rehash automatico a m=23 al superar alpha > 0.75");

    int comps = 0;
    int idx = ht.search("ciudad5", comps);
    check(idx == 5 && comps >= 1, "Busqueda exitosa regresa indice correcto y comparaciones >= 1");

    int idxMissing = ht.search("noexiste", comps);
    check(idxMissing == -1, "Busqueda de clave inexistente regresa -1");

    cout << "Stats finales -> m=" << s2.m << ", n=" << s2.n
         << ", alpha=" << s2.alpha << ", vacias=" << s2.emptyBuckets
         << ", lista mas larga=" << s2.longestChain
         << ", rehashes=" << s2.rehashes << "\n" << endl;
}

void testGraphAndAlgorithms() {
    cout << "=== Pruebas Graph (BFS, DFS y Dijkstra) ===" << endl;
    HashTable ht;
    Graph g;

    vector<string> names = {"a", "b", "c", "d", "e"};
    for (size_t i = 0; i < names.size(); i++) {
        int id = g.addVertex();
        ht.insert(names[i], id);
    }

    int comps = 0;
    int A = ht.search("a", comps);
    int B = ht.search("b", comps);
    int C = ht.search("c", comps);
    int D = ht.search("d", comps);
    int E = ht.search("e", comps);

    // Grafo dirigido hecho a mano:
    // A -> B: tren (60 min, 100 km) | carro (90 min, 110 km)
    // A -> C: tren (120 min, 80 km) | carro (50 min, 90 km)
    // B -> D: tren (50 min, 120 km) | carro (80 min, 100 km)
    // C -> D: tren (100 min, 70 km) | carro (40 min, 80 km)
    // C -> B: solo carro (20 min, 15 km) -> provoca relajacion extra y pop descartado
    // E -> D: tren (30 min, 30 km)  | carro (30 min, 30 km) -> E no es alcanzable desde A
    g.addEdge(A, B, 60, 100, 90, 110);
    g.addEdge(A, C, 120, 80, 50, 90);
    g.addEdge(B, D, 50, 120, 80, 100);
    g.addEdge(C, D, 100, 70, 40, 80);
    g.addEdge(C, B, -1, -1, 20, 15);
    g.addEdge(E, D, 30, 30, 30, 30);

    // 1. Prueba BFS desde A
    vector<int> levels;
    vector<int> bfsOrder = g.bfs(A, levels);
    vector<int> expectedBFS = {A, B, C, D};
    check(bfsOrder == expectedBFS, "BFS orden esperado: A -> B -> C -> D");
    check(levels[A] == 0 && levels[B] == 1 && levels[C] == 1 && levels[D] == 2 && levels[E] == -1,
          "BFS niveles correctos y E no alcanzable (-1)");

    // 2. Prueba DFS preorden desde A
    vector<int> dfsOrder = g.dfs(A);
    vector<int> expectedDFS = {A, B, D, C};
    check(dfsOrder == expectedDFS, "DFS preorden esperado: A -> B -> D -> C");

    // 3. Prueba Dijkstra: Tren por distancia (A -> C -> D = 150 km)
    DijkstraResult resTrainDist = g.dijkstra(A, Medio::TREN, Metrica::DISTANCIA);
    check(resTrainDist.dist[D] == 150 && resTrainDist.parent[D] == C && resTrainDist.parent[C] == A,
          "Dijkstra Tren (km): A -> C -> D = 150 km");

    // 4. Prueba Dijkstra: Tren por tiempo (A -> B -> D = 110 min)
    DijkstraResult resTrainTime = g.dijkstra(A, Medio::TREN, Metrica::TIEMPO);
    check(resTrainTime.dist[D] == 110 && resTrainTime.parent[D] == B && resTrainTime.parent[B] == A,
          "Dijkstra Tren (min): A -> B -> D = 110 min (ruta distinta a la mas corta)");

    // 5. Prueba Dijkstra: Carro por distancia (A -> C -> D = 170 km, y C -> B mejora B de 110 a 105)
    DijkstraResult resCarDist = g.dijkstra(A, Medio::CARRO, Metrica::DISTANCIA);
    check(resCarDist.dist[D] == 170 && resCarDist.dist[B] == 105 && resCarDist.discardedPops == 1,
          "Dijkstra Carro (km): A->C->B mejora a 105 km y genera 1 pop descartado");

    // 6. Prueba nodo inalcanzable en Dijkstra
    const int INF = numeric_limits<int>::max();
    check(resCarDist.dist[E] == INF, "Dijkstra marca E como inalcanzable (INF)");

    cout << "Contadores Dijkstra Carro (km) -> push=" << resCarDist.pushes
         << ", pop=" << resCarDist.pops
         << ", descartados=" << resCarDist.discardedPops
         << ", relajaciones=" << resCarDist.relaxations << endl;
}

int main() {
    testHashTable();
    testGraphAndAlgorithms();
    return 0;
}