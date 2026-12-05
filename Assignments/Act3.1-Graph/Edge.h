#pragma once
// Ya no se usa string

using namespace std;

template <class T>
struct Edge {
    T source;
    T target;
    int weight;

    Edge() : source(T()), target(T()), weight(0) {}
    Edge(T source, T target, int weight = 1)
        : source(source), target(target), weight(weight) {}
};