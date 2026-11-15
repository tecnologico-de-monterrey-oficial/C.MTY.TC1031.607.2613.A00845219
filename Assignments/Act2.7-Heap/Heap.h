#ifndef Heap_h
#define Heap_h

#include <vector>
#include <algorithm>

template <typename T>
class Heap {
private:
    vector<T> heap;
    void swap(int a, int b)
    void shiftDown();
public:
    Heap();
    Heap(std::vector<T> list);
    void push(T data);
    void print();
    void printTree(int indice, int space);
    void pop();
    void buildHeap();
};

// constructor
template <typename T>
Heap<T>::Heap() {
}

template <typename T>
void Heap<T>::push(T data) {
    // agregar elemento al final de la lista
    heap.push_back(T data);
    // determinar el indice del elemento agregado
    int indice = heap.size() -1;
    // calcular padre
    int padreIndice = (indice  -1)/2;
    while (padreIndice > 0) {
        // evaluar
        if (heap[indice] > heap[padreIndice]) {
            // cambiar valores
            std::swap(heap[indice], heap[padreIndice]);
            // hacer que el indice sea igual al padre 
            indice =  padreIndice;
        }
        else {
            return
        }
    }
}

// 
template <typename T>
Heap<T>::Heap(std::vector<T> list) {
    // buscar ultimo de los padres
    int ultpadre = list.size()/2 -1;
    // iterar desde el ultimo de los padres hasta el primero
    int padre = ultpadre;
    int elder;
    while (padre >= 0) {
        int aux = padre;
        // iterar mientras los hijos de aux sean padres
        while (aux >= ultpadre) {
            int first = aux *2+1;
            if (first == list.size()-1) {
                // tiene un hijo
                elder = first;
            }
            else {
                // tiene dos hijos, calcular el segundo
                int second = aux *2+2;
                // validar la prioridad
                elder = (list[first] > list[second]) ? first : second;
            }
            // comparar el mas grande de los hijos
            if (list[elder] > list[aux]) {
                // mayor de los es de mayor prioridad que el padre
                swap(list, aux, elder)
                // cambiar valor aux al de elder
                aux = elder;

            }
            else {
                aux = ultpadre+;
            }
        }
        // reducir valor del indice del padre actual
        padre--;
    }
}

template <typename T>
void Heap<T>::print() {
    for 
}

#endif