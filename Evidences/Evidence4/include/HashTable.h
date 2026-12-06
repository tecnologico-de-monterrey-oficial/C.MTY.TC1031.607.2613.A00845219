#ifndef HashTable_h
#define HashTable_h

#include <vector>
#include <list>
#include <string>

using namespace std;

// Estructura para almacenar un par clave-valor
struct HashEntry {
    string key;
    int value;
};

// Estructura para almacenar stats de la tabla hash
struct HashStats {
    int m;
    int n;
    double alpha;
    int emptyBuckets;
    int longestChain;
    int rehashes;
};

class HashTable {
private:
    vector<list<HashEntry>> table;
    int m;
    int n;
    int rehashes;

    // Validar si el número es primo
    static bool isPrime(int num) {
        if (num < 2) return false;
        if (num == 2) return true;
        if (num % 2 == 0) return false;
        for (int i = 3; i * i <= num; i += 2) {
            if (num % i == 0) return false;
        }
        return true;
    }

    // Obtener el siguiente numero primo mayor o igual a minVal
    static int nextPrime(int minVal) {
        int candidate = minVal;
        while (!isPrime(candidate)) {
            candidate++;
        }
        return candidate;
    }

    // Hash polinomial base 31 con método de Horner aplicando mod m en cada paso
    int hashFunction(const string& key, int modM) const {
        long long h = 0;
        for (size_t i = 0; i < key.size(); i++) {
            unsigned char c = static_cast<unsigned char>(key[i]);
            h = (h * 31 + c) % modM;
        }
        return static_cast<int>(h);
    }

    // Rehashing: duplicar tamaño y reinsertar elementos
    void rehash() {
        int newM = nextPrime(2 * m);
        vector<list<HashEntry>> newTable(newM);

        for (int i = 0; i < m; i++) {
            for (const HashEntry& entry : table[i]) {
                int idx = hashFunction(entry.key, newM);
                newTable[idx].push_back(entry);
            }
        }

        table = move(newTable);
        m = newM;
        rehashes++;
    }

public:
    HashTable(int initialSize = 11) : table(initialSize), m(initialSize), n(0), rehashes(0) {}

    void insert(const string& key, int value) {
        int idx = hashFunction(key, m);

        // Si la clave ya existe, actualiza su valor sin duplicarla
        for (HashEntry& entry : table[idx]) {
            if (entry.key == key) {
                entry.value = value;
                return;
            }
        }

        table[idx].push_back({key, value});
        n++;

        // Rehash si la carga supera 0.75
        if (static_cast<double>(n) / m > 0.75) {
            rehash();
        }
    }

    // Regresa el índice del vértice o -1 si no existe,  actualiza comparaciones
    int search(const string& key, int& comparisons) const {
        comparisons = 0;
        int idx = hashFunction(key, m);
        // Recorre la lista enlazada en la posicion idx
        for (const HashEntry& entry : table[idx]) {
            comparisons++;
            if (entry.key == key) {
                return entry.value;
            }
        }
        return -1;
    }

    HashStats getStats() const {
        HashStats stats;
        stats.m = m;
        stats.n = n;
        stats.alpha = (m > 0) ? static_cast<double>(n) / m : 0.0;
        stats.emptyBuckets = 0;
        stats.longestChain = 0;
        stats.rehashes = rehashes;

        // Calcular emptyBuckets y longestChain
        for (int i = 0; i < m; i++) {
            int chainLen = static_cast<int>(table[i].size());
            if (chainLen == 0) {
                stats.emptyBuckets++;
            }
            if (chainLen > stats.longestChain) {
                stats.longestChain = chainLen;
            }
        }
        return stats;
    }
};

#endif