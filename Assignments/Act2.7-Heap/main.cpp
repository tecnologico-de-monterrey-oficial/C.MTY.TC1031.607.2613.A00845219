#include <iostream>
#include <limits>
#include <vector>
#include "MaxHeap.h"
#include "MinHeap.h"

using namespace std;

int leerEntero(const string& mensaje) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            return valor;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada invalida. Ingresa un numero entero.\n";
    }
}

int seleccionarHeap() {
    int tipo;
    while (true) {
        tipo = leerEntero("Selecciona Heap (1 = MaxHeap, 2 = MinHeap): ");
        if (tipo == 1 || tipo == 2) {
            return tipo;
        }
        cout << "Opcion invalida. Elige 1 o 2.\n";
    }
}

void imprimirVector(const vector<int>& lista) {
    cout << "[ ";
    for (size_t i = 0; i < lista.size(); i++) {
        cout << lista[i] << " ";
    }
    cout << "]\n";
}

int main() {
    Heap<int> maxHeap;
    MinHeap<int> minHeap;
    int opcion = 0;

    do {
        cout << "\n========== HEAPs ==========\n";
        cout << "1. Insertar valor (MaxHeap / MinHeap)\n";
        cout << "2. Eliminar el tope \n";
        cout << "3. Consultar el tope \n";
        cout << "4. Verificar si esta vacio\n";
        cout << "5. Obtener el size\n";
        cout << "6. HeapSort (ascendente y descendente)\n";
        cout << "7. Salir\n";

        opcion = leerEntero("Elige una opcion: ");

        switch (opcion) {
            case 1: {
                int tipo = seleccionarHeap();
                int valor = leerEntero("Ingresa el valor a insertar: ");
                if (tipo == 1) {
                    maxHeap.push(valor);
                    cout << "MaxHeap actual: ";
                    maxHeap.print();
                } else {
                    minHeap.push(valor);
                    cout << "MinHeap actual: ";
                    minHeap.print();
                }
                break;
            }
            case 2: {
                int tipo = seleccionarHeap();
                try {
                    if (tipo == 1) {
                        cout << "Elemento eliminado del MaxHeap: " << maxHeap.pop() << "\n";
                    } else {
                        cout << "Elemento eliminado del MinHeap: " << minHeap.pop() << "\n";
                    }
                } catch (const out_of_range& e) {
                    cout << "Error: " << e.what() << "\n";
                }
                break;
            }
            case 3: {
                int tipo = seleccionarHeap();
                try {
                    if (tipo == 1) {
                        cout << "Tope del MaxHeap: " << maxHeap.top() << "\n";
                    } else {
                        cout << "Tope del MinHeap: " << minHeap.top() << "\n";
                    }
                } catch (const out_of_range& e) {
                    cout << "Error: " << e.what() << "\n";
                }
                break;
            }
            case 4: {
                int tipo = seleccionarHeap();
                if (tipo == 1) {
                    cout << (maxHeap.empty() ? "El MaxHeap esta vacio.\n" : "El MaxHeap NO esta vacio.\n");
                } else {
                    cout << (minHeap.empty() ? "El MinHeap esta vacio.\n" : "El MinHeap NO esta vacio.\n");
                }
                break;
            }
            case 5: {
                int tipo = seleccionarHeap();
                if (tipo == 1) {
                    cout << "Tamano del MaxHeap: " << maxHeap.size() << "\n";
                } else {
                    cout << "Tamano del MinHeap: " << minHeap.size() << "\n";
                }
                break;
            }
            case 6: {
                int n = leerEntero("Cuantos elementos tendra la lista? ");
                if (n <= 0) {
                    cout << "La lista debe tener al menos 1 elemento.\n";
                    break;
                }
                vector<int> lista;
                lista.reserve(n);
                for (int i = 0; i < n; i++) {
                    lista.push_back(leerEntero("Elemento " + to_string(i + 1) + ": "));
                }

                vector<int> ascendente = MinHeap<int>::heapSort(lista);
                vector<int> descendente = Heap<int>::heapSort(lista);

                cout << "\nLista original:    ";
                imprimirVector(lista);
                cout << "Orden ascendente:  ";
                imprimirVector(ascendente);
                cout << "Orden descendente: ";
                imprimirVector(descendente);
                break;
            }
            case 7:
                cout << "Saliendo del programa...\n";
                break;
            default:
                cout << "Opcion fuera de rango. Intenta de nuevo.\n";
                break;
        }
    } while (opcion != 7);

    return 0;
}