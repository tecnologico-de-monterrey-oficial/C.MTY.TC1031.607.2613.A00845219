#ifndef Graph_h
#define Graph_h

#include <iostream>
#include <vector>
#include <queue>
#include <stdexcept>
#include "Edge.h"

using namespace std;

// Dirigido y ponderado (Lista de adyacencia)
template <class T>
class Graph {
private:
    vector<T> vertices;
    vector<vector<Edge<T>>> adjList;
    int findVertex(T vertex);
    void dfsHelper(int index, vector<bool>& visited);

public:
    Graph() {}
    void addVertex(T vertex);
    void addEdge(Edge<T> edge);
    void addEdge(T source, T target, int weight);
    void removeVertex(T vertex);
    void removeEdge(T source, T target);
    void print();
    void bfs(T startVertex);
    void dfs(T startVertex);
};

// busca el vertice y devuelve su posicion en el vector
template <class T>
int Graph<T>::findVertex(T vertex) {
    for (int i = 0; i < (int)vertices.size(); i++) {
        if (vertices[i] == vertex) {
            return i;
        }
    }
    return -1;
}

// agrega un vertice nuevo
template <class T>
void Graph<T>::addVertex(T vertex) {
    if (findVertex(vertex) != -1) {
        throw invalid_argument("El vertice ya existe");
    }
    vertices.push_back(vertex);
    adjList.push_back(vector<Edge<T>>());
}

// agrega una arista recibiendo un objeto Edge
template <class T>
void Graph<T>::addEdge(Edge<T> edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);

    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existe");
    }

    // si la arista ya existe, actualiza su peso
    for (int i = 0; i < (int)adjList[sourceIndex].size(); i++) {
        if (adjList[sourceIndex][i].target == edge.target) {
            adjList[sourceIndex][i].weight = edge.weight;
            return;
        }
    }
    adjList[sourceIndex].push_back(edge);
}

// sobrecarga para mantener la misma interfaz que GraphM
template <class T>
void Graph<T>::addEdge(T source, T target, int weight) {
    addEdge(Edge<T>(source, target, weight));
}

// elimina un vertice y todas las aristas que apuntan a el
template <class T>
void Graph<T>::removeVertex(T vertex) {
    int index = findVertex(vertex);
    if (index == -1) {
        throw invalid_argument("El vertice no existe");
    }

    vertices.erase(vertices.begin() + index);
    adjList.erase(adjList.begin() + index);
    // elimina todas las aristas que apuntan al vertice eliminado
    for (int i = 0; i < (int)adjList.size(); i++) {
        for (int j = 0; j < (int)adjList[i].size(); j++) {
            if (adjList[i][j].target == vertex) {
                adjList[i].erase(adjList[i].begin() + j);
                j--;
            }
        }
    }
}

// elimina una arista
template <class T>
void Graph<T>::removeEdge(T source, T target) {
    int sourceIndex = findVertex(source);
    if (sourceIndex == -1) {
        throw invalid_argument("La fuente no existe");
    }
    // busca la arista en la lista de adyacencia del vertice fuente
    for (int j = 0; j < (int)adjList[sourceIndex].size(); j++) {
        if (adjList[sourceIndex][j].target == target) {
            adjList[sourceIndex].erase(adjList[sourceIndex].begin() + j);
            return;
        }
    }
    throw invalid_argument("La arista no existe");
}

// imprime la lista de adyacencia
template <class T>
void Graph<T>::print() {
    if (vertices.empty()) {
        cout << "(Grafo vacio)" << endl;
        return;
    }
    for (int i = 0; i < (int)vertices.size(); i++) {
        cout << vertices[i] << ": ";
        for (int j = 0; j < (int)adjList[i].size(); j++) {
            cout << "[" << adjList[i][j].target << ", " << adjList[i][j].weight << "] ";
        }
        cout << endl;
    }
}

// recorrido BFS (anchura)
template <class T>
void Graph<T>::bfs(T startVertex) {
    int start = findVertex(startVertex);
    if (start == -1) {
        throw invalid_argument("El vertice inicial no existe");
    }

    vector<bool> visited(vertices.size(), false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "BFS: ";
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        cout << vertices[current] << " ";

        for (int j = 0; j < (int)adjList[current].size(); j++) {
            int nextIndex = findVertex(adjList[current][j].target);
            if (nextIndex != -1 && !visited[nextIndex]) {
                visited[nextIndex] = true;
                q.push(nextIndex);
            }
        }
    }
    cout << endl;
}

// auxiliar recursivo para DFS
template <class T>
void Graph<T>::dfsHelper(int index, vector<bool>& visited) {
    visited[index] = true;
    cout << vertices[index] << " ";
    for (int j = 0; j < (int)adjList[index].size(); j++) {
        int nextIndex = findVertex(adjList[index][j].target);
        if (nextIndex != -1 && !visited[nextIndex]) {
            dfsHelper(nextIndex, visited);
        }
    }
}

// recorrido DFS (profundidad)
template <class T>
void Graph<T>::dfs(T startVertex) {
    int start = findVertex(startVertex);
    if (start == -1) {
        throw invalid_argument("El vertice inicial no existe");
    }

    vector<bool> visited(vertices.size(), false);
    cout << "DFS: ";
    dfsHelper(start, visited);
    cout << endl;
}

#endif