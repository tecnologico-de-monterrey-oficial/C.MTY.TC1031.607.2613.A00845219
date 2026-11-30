#ifndef Heap_h
#define Heap_h

#include <vector>
#include <iostream>
#include <stdexcept>
// Se elimino libreria functional y cmath ya que no se usan en el codigo, un error de la IA 
using namespace std;

template <typename T, typename Compare = std::greater<T>>
class Heap {
private:
    vector<T> heap;
    Compare comp;
    long long comparisons = 0;
    void swap(int a, int b);
    void shiftDown(int aux);
    void shiftUp(int index);
public:
    Heap() {};
    Heap(std::vector<T> list);
    void push(T data);
    T pop();
    T top();
    int size();
    bool empty();
    int height();
    long long getComparisons();
    void resetComparisons();
    static std::vector<T> heapSort(const std::vector<T>& list, long long& totalComparisons, int& maxHeight);
    void print();
    void printTree(int index, int space);
};

// shiftdown
template <typename T, typename Compare>
void Heap<T, Compare>::shiftDown(int aux) {
    // obtenemos el ultimo parent
    int lastParent = heap.size() / 2 - 1;
    // iteramos mientras los hijos de aux sean padres
    while (aux <= lastParent) {
        // calculamos el índice de primer hijo
        int first = aux * 2 + 1;
        // validar si aux tiene 2 hijos o 1 hijo
        // definimos una varibale para determinar cual hijo es mayor
        int elder;
        if (first == static_cast<int>(heap.size()) - 1) {
            // tiene un hijo
            elder = first;
        } else {
            // tiene dos hijos
            // calculamos el 2do hijo
            int second = aux * 2 + 2;
            // validamos cual es que tiene mayor prioridad
            comparisons++;
            elder = comp(heap[first], heap[second]) ? first : second;
        }
        // comparamos si el más grande de los hijos es mayor a aux
        comparisons++;
        if (comp(heap[elder], heap[aux])) {
            // el mayor de los hijos es de mayor priodidad que el padre
            swap(aux, elder);
            // cambiamos el valor de aux igual a elder
            aux = elder;
        } else {
            aux = lastParent+1;
        }
    }
}

// shiftup
template <typename T, typename Compare>
void Heap<T, Compare>::shiftUp(int index) {
    // itero mientras el índice sea mayor a 0
    while (index > 0) {
        // encuentro el indice del padre
        int father = (index - 1) / 2;
        // comparo si el valor del indice tiene mayor prioridad que el valor del padre
        comparisons++;
        if (comp(heap[index], heap[father])) {
            // si es mayor
            // intercambio los valores
            swap(index, father);
            // hago que el indice sea igual al padre
            index = father;
        } else {
            // no es mayor
            // me salgo de la función
            return;
        }
    }
}

// constructor en base a una lista
template <typename T, typename Compare>
Heap<T, Compare>::Heap(std::vector<T> list) {
    // actualizamos heap con el valor de list
    heap = list;
    // determinar cual es el último de los padres
    int lastParent = heap.size() / 2 - 1;
    // iteramos desde el último de los padres hasta el primero
    int parent = lastParent;
    while (parent >= 0) {
        shiftDown(parent);
        // decrementamos el valor del indice del padre actual
        parent--;
    }
}

// swap function to swap two elements in the heap
template <typename T, typename Compare>
void Heap<T, Compare>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

template <typename T, typename Compare>
T Heap<T, Compare>::pop() {
    if (heap.size() > 0) {
        T data = heap[0];
        heap[0] = heap[heap.size()-1];
        heap.pop_back();
        if (!heap.empty()) {
            shiftDown(0);
        }
        return data;
    }
    throw std::out_of_range("Heap is empty");
}

template <typename T, typename Compare>
void Heap<T, Compare>::push(T data) {
    // agrego el elemento al final de lista
    heap.push_back(data);
    // determino el índice del elemento agregado y lo subo
    shiftUp(heap.size()-1);
}

template <typename T, typename Compare>
T Heap<T, Compare>::top() {
    if (heap.size() > 0) {
        return heap[0];
    }
    throw std::out_of_range("Heap is empty");
}

template <typename T, typename Compare>
int Heap<T, Compare>::size() {
    return heap.size();
}

template <typename T, typename Compare>
bool Heap<T, Compare>::empty() {
    return heap.empty();
}

template <typename T, typename Compare>
int Heap<T, Compare>::height() {
    if (heap.empty()) {
        return 0;
    }
    return static_cast<int>(floor(log2(heap.size()))) + 1;
}

template <typename T, typename Compare>
long long Heap<T, Compare>::getComparisons() {
    return comparisons;
}

template <typename T, typename Compare>
void Heap<T, Compare>::resetComparisons() {
    comparisons = 0;
}

template <typename T, typename Compare>
std::vector<T> Heap<T, Compare>::heapSort(const std::vector<T>& list, long long& totalComparisons, int& maxHeight) {
    Heap<T, Compare> h;
    for (size_t i = 0; i < list.size(); i++) {
        h.push(list[i]);
    }
    maxHeight = h.height();

    std::vector<T> sorted;
    sorted.reserve(list.size());
    while (!h.empty()) {
        sorted.push_back(h.pop());
    }
    totalComparisons = h.getComparisons();
    return sorted;
}

// print function to print the elements of the heap
template <typename T, typename Compare>
void Heap<T, Compare>::print() {
    for (int i = 0; i < heap.size(); i++) {
        cout << heap[i] << " ";
    }
    cout << endl;
}

// print del tree
template <typename T, typename Compare>
void Heap<T, Compare>::printTree(int index, int space) {
    if (index >= heap.size()) {
        return;
    }
    space += 5;
    printTree(2 * index + 2, space);
    cout << endl;
    for (int i = 5; i < space; i++) {
        cout << " ";
    }
    cout << heap[index] << "\n";
    printTree(2 * index + 1, space);
}

#endif