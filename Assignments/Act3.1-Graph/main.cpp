#include <iostream>
#include <string>
#include <limits>
#include "GraphM.h"
#include "Graph.h"

using namespace std;

// Como GraphM y Graph son dirigidos, para un grafo no dirigido
// agregamos la arista en ambos sentidos
template <class GraphType, class T>
void addUndirectedEdge(GraphType& graph, T a, T b, int weight) {
    graph.addEdge(a, b, weight);
    graph.addEdge(b, a, weight);
}


template <class GraphType>
void menuGrafo(GraphType& graph, const string& titulo) {
    int opcion = 0;

    while (opcion != 10) {
        cout << "\n======================================" << endl;
        cout << "  MENU - " << titulo << endl;
        cout << "======================================" << endl;
        cout << "1. Agregar vertice" << endl;
        cout << "2. Agregar arista dirigida" << endl;
        cout << "3. Agregar arista no dirigida" << endl;
        cout << "4. Eliminar vertice" << endl;
        cout << "5. Eliminar arista" << endl;
        cout << "6. Imprimir grafo" << endl;
        cout << "7. Recorrido BFS" << endl;
        cout << "8. Recorrido DFS" << endl;
        cout << "10. Regresar al menu principal" << endl;
        cout << "Elige una opcion: ";

        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida." << endl;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        try {
            if (opcion == 1) {
                string v;
                cout << "Nombre del vertice: ";
                getline(cin, v);
                graph.addVertex(v);
                cout << "Vertice agregado." << endl;
            } else if (opcion == 2) {
                string origen, destino;
                int peso;
                cout << "Vertice origen: ";
                getline(cin, origen);
                cout << "Vertice destino: ";
                getline(cin, destino);
                cout << "Peso: ";
                cin >> peso;
                graph.addEdge(origen, destino, peso);
                cout << "Arista dirigida agregada." << endl;
            } else if (opcion == 3) {
                string a, b;
                int peso;
                cout << "Vertice A: ";
                getline(cin, a);
                cout << "Vertice B: ";
                getline(cin, b);
                cout << "Peso: ";
                cin >> peso;
                addUndirectedEdge(graph, a, b, peso);
                cout << "Arista no dirigida agregada." << endl;
            } else if (opcion == 4) {
                string v;
                cout << "Vertice a eliminar: ";
                getline(cin, v);
                graph.removeVertex(v);
                cout << "Vertice eliminado." << endl;
            } else if (opcion == 5) {
                string origen, destino;
                cout << "Vertice origen: ";
                getline(cin, origen);
                cout << "Vertice destino: ";
                getline(cin, destino);
                graph.removeEdge(origen, destino);
                cout << "Arista eliminada." << endl;
            } else if (opcion == 6) {
                cout << endl;
                graph.print();
            } else if (opcion == 7) {
                string inicio;
                cout << "Vertice inicial para BFS: ";
                getline(cin, inicio);
                graph.bfs(inicio);
            } else if (opcion == 8) {
                string inicio;
                cout << "Vertice inicial para DFS: ";
                getline(cin, inicio);
                graph.dfs(inicio);
            } else if (opcion != 10) {
                cout << "Opcion no valida." << endl;
            }
        } catch (const exception& e) {
            cout << "[Error] " << e.what() << endl;
        }
    }
}

int main() {
    GraphM<string> graphMatriz;
    Graph<string> graphLista;
    int modo = 0;

    while (modo != 3) {
        cout << "\n======================================" << endl;
        cout << "      PRUEBA DE ADT DE GRAFOS" << endl;
        cout << "======================================" << endl;
        cout << "1. Grafo con Matriz de Adyacencia (GraphM)" << endl;
        cout << "2. Grafo con Lista de Adyacencia (Graph)" << endl;
        cout << "3. Salir" << endl;
        cout << "Selecciona una opcion: ";

        if (!(cin >> modo)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida." << endl;
            continue;
        }

        if (modo == 1) {
            menuGrafo(graphMatriz, "MATRIZ DE ADYACENCIA (GraphM)");
        } else if (modo == 2) {
            menuGrafo(graphLista, "LISTA DE ADYACENCIA (Graph)");
        } else if (modo == 3) {
            cout << "Programa finalizado." << endl;
        } else {
            cout << "Opcion no valida." << endl;
        }
    }

    return 0;
}