#ifndef Graph_h
#define Graph_h

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <limits>
#include <stdexcept>
#include "Heap.h"

using namespace std;

enum class Medio { TREN, CARRO };
enum class Metrica { DISTANCIA, TIEMPO };

struct Edge {
    int target;
    int trainTime; // minutos, -1 si no existe
    int trainDist; // km, -1 si no existe
    int carTime;   // minutos, -1 si no existe
    int carDist;   // km, -1 si no existe

    Edge(int t, int tTime = -1, int tDist = -1, int cTime = -1, int cDist = -1)
        : target(t), trainTime(tTime), trainDist(tDist), carTime(cTime), carDist(cDist) {}
};

struct DijkstraNode {
    int vertex;
    int dist;

    bool operator<(const DijkstraNode& other) const {
        return dist < other.dist;
    }
};

struct DijkstraResult {
    vector<int> dist;
    vector<int> parent;
    int pushes = 0;
    int pops = 0;
    int discardedPops = 0;
    int relaxations = 0;
};

class Graph {
private:
    vector<vector<Edge>> adjList;

    void dfsHelper(int index, vector<bool>& visited, vector<int>& order) const {
        visited[index] = true;
        order.push_back(index);
        for (int j = 0; j < (int)adjList[index].size(); j++) {
            int nextIndex = adjList[index][j].target;
            if (!visited[nextIndex]) {
                dfsHelper(nextIndex, visited, order);
            }
        }
    }

    int getWeight(const Edge& e, Medio medio, Metrica metrica) const {
        if (medio == Medio::TREN) {
            return (metrica == Metrica::DISTANCIA) ? e.trainDist : e.trainTime;
        }
        return (metrica == Metrica::DISTANCIA) ? e.carDist : e.carTime;
    }

public:
    Graph() {}

    int addVertex() {
        adjList.push_back(vector<Edge>());
        return (int)adjList.size() - 1;
    }

    int numVertices() const {
        return (int)adjList.size();
    }

    const vector<Edge>& getNeighbors(int u) const {
        return adjList[u];
    }

    void addEdge(int source, int target, int tTime, int tDist, int cTime, int cDist) {
        if (source < 0 || source >= (int)adjList.size() || target < 0 || target >= (int)adjList.size()) {
            throw invalid_argument("La fuente o el destino no existe");
        }
        adjList[source].push_back(Edge(target, tTime, tDist, cTime, cDist));
    }

    // Se agrego metodo para ordenar listas albabeticamente usando HeapSort
    void sortAdjacencyLists(const vector<string>& normNames, const vector<string>& originalNames) {
        struct EdgeWrapper {
            Edge edge;
            string norm;
            string orig;
        };
        struct EdgeAscCompare {
            bool operator()(const EdgeWrapper& a, const EdgeWrapper& b) const {
                if (a.norm != b.norm) return a.norm < b.norm;
                return a.orig < b.orig;
            }
        };
        // Iteramos sobre cada lista de adyacencia y la ordenamos
        for (size_t u = 0; u < adjList.size(); u++) {
            if (adjList[u].size() <= 1) continue;
            vector<EdgeWrapper> wrapped;
            wrapped.reserve(adjList[u].size());
            for (size_t j = 0; j < adjList[u].size(); j++) {
                int v = adjList[u][j].target;
                wrapped.push_back({adjList[u][j], normNames[v], originalNames[v]});
            }
            long long comps = 0;
            int maxH = 0;
            vector<EdgeWrapper> sorted = Heap<EdgeWrapper, EdgeAscCompare>::heapSort(wrapped, comps, maxH);
            for (size_t j = 0; j < sorted.size(); j++) {
                adjList[u][j] = sorted[j].edge;
            }
        }
    }

    // Recorrido BFS: devuelve orden de visita y llena levels (-1 si no es alcanzable)
    vector<int> bfs(int start, vector<int>& levels) const {
        if (start < 0 || start >= (int)adjList.size()) {
            throw invalid_argument("El vertice inicial no existe");
        }

        vector<bool> visited(adjList.size(), false);
        levels.assign(adjList.size(), -1);
        vector<int> order;
        queue<int> q;

        visited[start] = true;
        levels[start] = 0;
        q.push(start);

        while (!q.empty()) {
            int current = q.front();
            q.pop();
            order.push_back(current);

            for (int j = 0; j < (int)adjList[current].size(); j++) {
                int nextIndex = adjList[current][j].target;
                if (!visited[nextIndex]) {
                    visited[nextIndex] = true;
                    levels[nextIndex] = levels[current] + 1;
                    q.push(nextIndex);
                }
            }
        }
        return order;
    }

    // Recorrido DFS en preorden recursivo
    vector<int> dfs(int start) const {
        if (start < 0 || start >= (int)adjList.size()) {
            throw invalid_argument("El vertice inicial no existe");
        }

        vector<bool> visited(adjList.size(), false);
        vector<int> order;
        dfsHelper(start, visited, order);
        return order;
    }

    // Dijkstra con MinHeap propio y eliminacion perezosa
    DijkstraResult dijkstra(int start, Medio medio, Metrica metrica) const {
        if (start < 0 || start >= (int)adjList.size()) {
            throw invalid_argument("El vertice inicial no existe");
        }

        const int INF = numeric_limits<int>::max();
        int n = (int)adjList.size();

        DijkstraResult res;
        res.dist.assign(n, INF);
        res.parent.assign(n, -1);

        Heap<DijkstraNode, less<DijkstraNode>> minHeap;

        res.dist[start] = 0;
        minHeap.push({start, 0});
        res.pushes++;

        while (!minHeap.empty()) {
            DijkstraNode current = minHeap.pop();
            res.pops++;

            // Eliminacion perezosa: descartar entradas obsoletas
            if (current.dist > res.dist[current.vertex]) {
                res.discardedPops++;
                continue;
            }

            for (int j = 0; j < (int)adjList[current.vertex].size(); j++) {
                const Edge& e = adjList[current.vertex][j];
                int w = getWeight(e, medio, metrica);
                if (w < 0) continue; // No existe conexion por ese medio

                if (res.dist[current.vertex] != INF && res.dist[current.vertex] + w < res.dist[e.target]) {
                    res.dist[e.target] = res.dist[current.vertex] + w;
                    res.parent[e.target] = current.vertex;
                    res.relaxations++;
                    minHeap.push({e.target, res.dist[e.target]});
                    res.pushes++;
                }
            }
        }

        return res;
    }
};

#endif