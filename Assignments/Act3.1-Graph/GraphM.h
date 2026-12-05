#ifndef GraphM_h
#define GraphM_h

#include <iostream>
#include <vector>
#include <queue>
#include <stdexcept>
#include "Edge.h"

using namespace std;

// Dirigido y ponderado
template <class T>
class GraphM {
private:
    vector<vector<int>> matrix;
    vector<T> vertices;
    int size;
    int findVertex(T vertex);
    void dfsHelper(int index, vector<bool>& visited);

public:
    GraphM();
    void addVertex(T vertex);
    void addEdge(T source, T target, int weight);
    void addEdge(Edge<T> edge);
    void removeVertex(T vertex);
    void removeEdge(T source, T target);
    void print();
    void bfs(T startVertex);
    void dfs(T startVertex);
};

template <class T>
GraphM<T>::GraphM() {
    size = 0;
}

// encuentra vertice y regresa su posicion en el vector
template <class T>
int GraphM<T>::findVertex(T vertex) {
    for (int i = 0; i < size; i++) {
        if (vertices[i] == vertex) {
            return i;
        }
    }
    return -1;
}

// agrega un vertice
template <class T>
void GraphM<T>::addVertex(T vertex) {
    if (findVertex(vertex) != -1) {
        throw invalid_argument("El vertice ya existe");
    }
    vertices.push_back(vertex);
    // agrega una columna y una fila a la matriz de adyacencia
    for (int i = 0; i < size; i++) {
        matrix[i].push_back(0);
    }
    size++;
    matrix.push_back(vector<int>(size, 0));
}

// agregar arista
template <class T>
void GraphM<T>::addEdge(T source, T target, int weight) {
    // validar que los vertices existen
    int sourceIndex = findVertex(source);
    int targetIndex = findVertex(target);
    // si existen se agrega la arista a la matriz de adyacencia
    if (sourceIndex != -1 && targetIndex != -1) {
        matrix[sourceIndex][targetIndex] = weight;
    } else {
        throw invalid_argument("La fuente o el destino no existe");
    }
}

// sobrecarga para mantener la misma interfaz que Graph
template <class T>
void GraphM<T>::addEdge(Edge<T> edge) {
    addEdge(edge.source, edge.target, edge.weight);
}

// elimina un vertice y sus conexiones
template <class T>
void GraphM<T>::removeVertex(T vertex) {
    int index = findVertex(vertex);
    if (index == -1) {
        throw invalid_argument("El vertice no existe");
    }
    vertices.erase(vertices.begin() + index);
    matrix.erase(matrix.begin() + index);
    for (int i = 0; i < (int)matrix.size(); i++) {
        matrix[i].erase(matrix[i].begin() + index);
    }
    size--;
}

// elimina una arista
template <class T>
void GraphM<T>::removeEdge(T source, T target) {
    int sourceIndex = findVertex(source);
    int targetIndex = findVertex(target);
    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existe");
    }
    if (matrix[sourceIndex][targetIndex] == 0) {
        throw invalid_argument("La arista no existe");
    }
    matrix[sourceIndex][targetIndex] = 0;
}

// imprime la matriz de adyacencia
template <class T>
void GraphM<T>::print() {
    if (size == 0) {
        cout << "(Grafo vacio)" << endl;
        return;
    }
    cout << "\t";
    for (int i = 0; i < size; i++) {
        cout << vertices[i] << "\t";
    }
    cout << endl;

    for (int i = 0; i < size; i++) {
        cout << vertices[i] << "\t";
        for (int j = 0; j < size; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
}

// recorrido BFS
template <class T>
void GraphM<T>::bfs(T startVertex) {
    int start = findVertex(startVertex);
    if (start == -1) {
        throw invalid_argument("El vertice inicial no existe");
    }

    vector<bool> visited(size, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "BFS: ";
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        cout << vertices[current] << " ";

        for (int j = 0; j < size; j++) {
            if (matrix[current][j] != 0 && !visited[j]) {
                visited[j] = true;
                q.push(j);
            }
        }
    }
    cout << endl;
}

// auxiliar recursivo para DFS
template <class T>
void GraphM<T>::dfsHelper(int index, vector<bool>& visited) {
    visited[index] = true;
    cout << vertices[index] << " ";
    for (int j = 0; j < size; j++) {
        if (matrix[index][j] != 0 && !visited[j]) {
            dfsHelper(j, visited);
        }
    }
}

// recorrido DFS de profundidad
template <class T>
void GraphM<T>::dfs(T startVertex) {
    int start = findVertex(startVertex);
    if (start == -1) {
        throw invalid_argument("El vertice inicial no existe");
    }

    vector<bool> visited(size, false);
    cout << "DFS: ";
    dfsHelper(start, visited);
    cout << endl;
}

#endif