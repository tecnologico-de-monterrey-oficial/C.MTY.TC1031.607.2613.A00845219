#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <functional>
#include "Heap.h"
#include "BST.h"

using namespace std;

void printTest(const string& nombre, const string& esperado, const string& obtenido, bool paso) {
    cout << (paso ? "[PASS] " : "[FAIL] ") << nombre << "\n"
              << "       Esperado: " << esperado << "\n"
              << "       Obtenido: " << obtenido << "\n";
}

std::string vecToStr(const std::vector<int>& v) {
    std::string s = "[";
    for (size_t i = 0; i < v.size(); i++) {
        s += to_string(v[i]);
        if (i + 1 < v.size()) s += ", ";
    }
    return s + "]";
}

int main() {
    cout << "      PRUEBAS HEAP Y HEAPSORT    \n";;

    // Heap vacio
    Heap<int> maxH;
    bool excepcionPop = false;
    bool excepcionTop = false;
    try { maxH.pop(); } catch (const out_of_range&) { excepcionPop = true; }
    try { maxH.top(); } catch (const out_of_range&) { excepcionTop = true; }

    printTest(
        "Heap vacio (empty, size, height, excepciones)",
        "empty=1, size=0, height=0, pop/top lanzan excepcion",
        "empty=" + to_string(maxH.empty()) + ", size=" + to_string(maxH.size()) +
        ", height=" + to_string(maxH.height()) + ", exPop=" + to_string(excepcionPop) +
        ", exTop=" + to_string(excepcionTop),
        maxH.empty() && maxH.size() == 0 && maxH.height() == 0 && excepcionPop && excepcionTop
    );

    // Heap con 1 elemento
    maxH.push(42);
    int topVal = maxH.top();
    int h1 = maxH.height();
    int popVal = maxH.pop();
    printTest(
        "Heap con 1 elemento",
        "top=42, height=1, pop=42, empty=1",
        "top=" + to_string(topVal) + ", height=" + to_string(h1) +
        ", pop=" + to_string(popVal) + ", empty=" + to_string(maxH.empty()),
        topVal == 42 && h1 == 1 && popVal == 42 && maxH.empty()
    );

    // MaxHeap con duplicados
    vector<int> datos = {10, 5, 20, 20, 1, 15, 5};
    for (int x : datos) maxH.push(x);
    int alturaMax = maxH.height();
    vector<int> extraidosMax;
    while (!maxH.empty()) extraidosMax.push_back(maxH.pop());
    vector<int> esperadoMax = {20, 20, 15, 10, 5, 5, 1};

    printTest(
        "MaxHeap con duplicados (extraccion descendente)",
        vecToStr(esperadoMax) + ", height=3, comps>0",
        vecToStr(extraidosMax) + ", height=" + to_string(alturaMax) +
        ", comps=" + to_string(maxH.getComparisons()),
        extraidosMax == esperadoMax && alturaMax == 3 && maxH.getComparisons() > 0
    );

    // MinHeap con duplicados
    Heap<int, std::less<int>> minH;
    for (int x : datos) minH.push(x);
    vector<int> extraidosMin;
    while (!minH.empty()) extraidosMin.push_back(minH.pop());
    vector<int> esperadoMin = {1, 5, 5, 10, 15, 20, 20};

    printTest(
        "MinHeap con duplicados (extraccion ascendente)",
        vecToStr(esperadoMin) + ", comps>0",
        vecToStr(extraidosMin) + ", comps=" + to_string(minH.getComparisons()),
        extraidosMin == esperadoMin && minH.getComparisons() > 0
    );

    // HeapSort vacio, 1 elemento y varios
    long long c1 = 0, c2 = 0;
    int mh1 = 0, mh2 = 0;
    vector<int> vacio = {};
    auto resVacio = Heap<int>::heapSort(vacio, c1, mh1);
    auto resSortMin = Heap<int, less<int>>::heapSort(datos, c2, mh2);

    printTest(
        "HeapSort (vector vacio y vector con duplicados ascendente)",
        "vacio=[], asc=" + vecToStr(esperadoMin),
        "vacio=" + vecToStr(resVacio) + ", asc=" + vecToStr(resSortMin) +
        " (comps=" + to_string(c2) + ", maxH=" + to_string(mh2) + ")",
        resVacio.empty() && resSortMin == esperadoMin
    );

    cout << "           PRUEBAS PARTE BST           \n";

    // BST vacío
    BST<int> bst;
    auto busqVacia = bst.search(100);
    printTest(
        "BST vacio (size, height, search, inOrder)",
        "size=0, height=0, search={0,0}, inOrder=0",
        "size=" + to_string(bst.size()) + ", height=" + to_string(bst.height()) +
        ", search={" + to_string(busqVacia.first) + "," + to_string(busqVacia.second) + "}" +
        ", inOrder=" + to_string(bst.inOrder().size()),
        bst.size() == 0 && bst.height() == 0 && busqVacia.first == 0 && busqVacia.second == 0 && bst.inOrder().empty()
    );

    // BST con elementos repetidos (no crea nodos extra, suma contador)
    bst.insert(50);
    bst.insert(50);
    bst.insert(50);
    auto busqRep = bst.search(50);
    printTest(
        "BST con insercion repetida (50 tres veces)",
        "size=1, height=1, count=3, comps=1",
        "size=" + to_string(bst.size()) + ", height=" + to_string(bst.height()) +
        ", count=" + to_string(busqRep.first) + ", comps=" + to_string(busqRep.second),
        bst.size() == 1 && bst.height() == 1 && busqRep.first == 3 && busqRep.second == 1
    );

    // BST balanceado, busqueda existente y no existente
    bst.insert(30);
    bst.insert(70);
    bst.insert(30);
    bst.insert(20);
    bst.insert(80);
    auto busqExiste = bst.search(30);
    auto busqNoExiste = bst.search(99);
    auto inord = bst.inOrder();

    string inordStr = "";
    for (const auto& p : inord) {
        inordStr += "(" + to_string(p.first) + ":" + to_string(p.second) + ") ";
    }

    printTest(
        "BST busqueda existente (30) y no existente (99)",
        "30->count=2, 99->count=0 (comps>0), size=5, height=3",
        "30->count=" + to_string(busqExiste.first) + " (comps=" + to_string(busqExiste.second) + "), " +
        "99->count=" + to_string(busqNoExiste.first) + " (comps=" + to_string(busqNoExiste.second) + "), " +
        "size=" + to_string(bst.size()) + ", height=" + to_string(bst.height()),
        busqExiste.first == 2 && busqNoExiste.first == 0 && busqNoExiste.second > 0 && bst.size() == 5 && bst.height() == 3
    );

    printTest(
        "BST recorrido inOrder (llave:conteo)",
        "(20:1) (30:2) (50:3) (70:1) (80:1) ",
        inordStr,
        inordStr == "(20:1) (30:2) (50:3) (70:1) (80:1) "
    );

    // BST degenerado 
    BST<int> bstDegenerado;
    for (int i = 1; i <= 5; i++) bstDegenerado.insert(i);
    printTest(
        "BST caso degenerado (insercion ordenada 1..5)",
        "size=5, height=5 (peor caso O(n))",
        "size=" + to_string(bstDegenerado.size()) + ", height=" + to_string(bstDegenerado.height()),
        bstDegenerado.size() == 5 && bstDegenerado.height() == 5
    );

    return 0;
}