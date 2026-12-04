#ifndef MaxHeap_h
#define MaxHeap_h

#include <iostream>
#include <stdexcept>
#include <vector>

template <typename T>
class Heap {
private:
    std::vector<T> heap;
    void swap(int a, int b);
    void shiftDown(int aux);
public:
    Heap() {}
    Heap(std::vector<T> list);
    void push(T data);
    T pop();
    T top() const;
    bool empty() const;
    int size() const;
    static std::vector<T> heapSort(const std::vector<T>& list);
    void print() const;
    void printTree(int index, int space) const;
};

// shiftdown
template <typename T>
void Heap<T>::shiftDown(int aux) {
    // obtenemos el ultimo parent
    int n = static_cast<int>(heap.size());
    int lastParent = n / 2 - 1;
    // iteramos mientras los hijos de aux sean padres
    while (aux <= lastParent) {
        // calculamos el indice del primer hijo
        int first = aux * 2 + 1;
        // validar si aux tiene 2 hijos o 1 hijo
        int elder;
        if (first == n - 1) {
            // tiene un hijo
            elder = first;
        } else {
            // tiene dos hijos, calculamos el 2do hijo
            int second = aux * 2 + 2;
            // validamos cual es el que tiene mayor prioridad
            elder = (heap[first] > heap[second]) ? first : second;
        }
        // comparamos si el mas grande de los hijos es mayor a aux
        if (heap[elder] > heap[aux]) {
            swap(aux, elder);
            aux = elder;
        } else {
            aux = lastParent + 1;
        }
    }
}

// constructor en base a una lista
template <typename T>
Heap<T>::Heap(std::vector<T> list) {
    // actualizamos heap con el valor de list
    heap = list;
    // determinar cual es el ultimo de los padres
    int lastParent = static_cast<int>(heap.size()) / 2 - 1;
    // iteramos desde el ultimo de los padres hasta el primero
    int parent = lastParent;
    while (parent >= 0) {
        shiftDown(parent);
        parent--;
    }
}

// swap para intercambiar dos elementos en el heap
template <typename T>
void Heap<T>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

template <typename T>
T Heap<T>::pop() {
    if (!heap.empty()) {
        T data = heap[0];
        heap[0] = heap[heap.size() - 1];
        heap.pop_back();
        if (!heap.empty()) {
            shiftDown(0);
        }
        return data;
    }
    throw std::out_of_range("El MaxHeap esta vacio");
}

template <typename T>
void Heap<T>::push(T data) {
    // agrego el elemento al final de lista
    heap.push_back(data);
    // determino el indice del elemento agregado
    int index = static_cast<int>(heap.size()) - 1;
    // itero mientras no llegue a la raiz
    while (index > 0) {
        // encuentro el indice del padre
        int father = (index - 1) / 2;
        // comparo si el valor del indice es mayor al valor del padre
        if (heap[index] > heap[father]) {
            swap(index, father);
            index = father;
        } else {
            return;
        }
    }
}

template <typename T>
T Heap<T>::top() const {
    if (!heap.empty()) {
        return heap[0];
    }
    throw std::out_of_range("El MaxHeap esta vacio");
}

template <typename T>
bool Heap<T>::empty() const {
    return heap.empty();
}

template <typename T>
int Heap<T>::size() const {
    return static_cast<int>(heap.size());
}

// Ordena en orden descendente usando MaxHeap
template <typename T>
std::vector<T> Heap<T>::heapSort(const std::vector<T>& list) {
    Heap<T> auxHeap(list);
    std::vector<T> sorted;
    sorted.reserve(list.size());
    while (!auxHeap.empty()) {
        sorted.push_back(auxHeap.pop());
    }
    return sorted;
}

// imprimir los elementos del heap
template <typename T>
void Heap<T>::print() const {
    for (int i = 0; i < static_cast<int>(heap.size()); i++) {
        std::cout << heap[i] << " ";
    }
    std::cout << std::endl;
}

// print del tree
template <typename T>
void Heap<T>::printTree(int index, int space) const {
    if (index >= static_cast<int>(heap.size())) {
        return;
    }
    space += 5;
    printTree(2 * index + 2, space);
    std::cout << std::endl;
    for (int i = 5; i < space; i++) {
        std::cout << " ";
    }
    std::cout << heap[index] << "\n";
    printTree(2 * index + 1, space);
}

#endif