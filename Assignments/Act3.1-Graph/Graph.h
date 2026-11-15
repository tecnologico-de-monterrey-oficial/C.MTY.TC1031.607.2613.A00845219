#ifndef Graph_h
#define Graph_h

#include <vector>
#include "Edge.h"

using namespace std;

class Graph {
private:
    vector<string> vertices;
    vector< vector<Edge> > adjList;
    int findVertex(string vertex);
public:
    Graph() {};
    void addVertex(string vertex);
    void addEdge(Edge edge);
    void print();
};

int Graph::findVertex(string vertex) {
    // busca el vertice y devuelve posicion en el vector

}

void Graph::print() {
    for (int i=0; i < vertices.size(); i++) {
        cout<< vertices[i] << ": ";
        for (int j=0; j < adjList[i].size(); j++) {
            cout <<
        }
    }
}

#endif