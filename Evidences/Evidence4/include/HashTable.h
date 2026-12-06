#ifndef HashTable_h
#define HashTable_h

#include <vector>
#include <list>
#include <string>

// Se agrego enum para seleccionar el modo de hash polinomial o primer caracter
enum class HashMode { POLINOMIAL, PRIMER_CARACTER };

// Estructura para almacenar cada entrada de la tabla hash
struct HashEntry {
    std::string key;
    int value;
};

// Estructura para almacenar stats de la tabla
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
    std::vector<std::list<HashEntry>> table;
    int m;
    int n;
    int rehashes;
    HashMode mode;

    // Metodo para determinar si un numero es primo
    static bool isPrime(int num) {
        if (num < 2) return false;
        if (num == 2) return true;
        if (num % 2 == 0) return false;
        for (int i = 3; i * i <= num; i += 2) {
            if (num % i == 0) return false;
        }
        return true;
    }

    // Metodo para encontrar el siguiente primo mayor o igual a minVal
    static int nextPrime(int minVal) {
        int candidate = minVal;
        while (!isPrime(candidate)) {
            candidate++;
        }
        return candidate;
    }

    int hashFunction(const std::string& key, int modM) const {
        if (mode == HashMode::PRIMER_CARACTER) {
            // se agrego manejo de cadena vacia para evitar error de acceso a key
            if (key.empty()) return 0;
            unsigned char c = static_cast<unsigned char>(key[0]);
            return static_cast<int>(c) % modM;
        }
        // Hash polinomial base 31 con metodo de Horner aplicando mod m en cada paso
        long long h = 0;
        for (size_t i = 0; i < key.size(); i++) {
            unsigned char c = static_cast<unsigned char>(key[i]);
            h = (h * 31 + c) % modM;
        }
        return static_cast<int>(h);
    }

    void rehash() {
        int newM = nextPrime(2 * m);
        std::vector<std::list<HashEntry>> newTable(newM);

        for (int i = 0; i < m; i++) {
            for (const HashEntry& entry : table[i]) {
                int idx = hashFunction(entry.key, newM);
                newTable[idx].push_back(entry);
            }
        }

        table = std::move(newTable);
        m = newM;
        rehashes++;
    }

public:
    // Constructor con tamaño inicial y modo de hash
    HashTable(int initialSize = 11, HashMode hashMode = HashMode::POLINOMIAL)
        : table(initialSize), m(initialSize), n(0), rehashes(0), mode(hashMode) {}

    void insert(const std::string& key, int value) {
        int idx = hashFunction(key, m);

        for (HashEntry& entry : table[idx]) {
            if (entry.key == key) {
                entry.value = value;
                return;
            }
        }

        table[idx].push_back({key, value});
        n++;

        if (static_cast<double>(n) / m > 0.75) {
            rehash();
        }
    }

    // Regresa el indice del vertice o -1 si no existe, actualiza comparisiones
    int search(const std::string& key, int& comparisons) const {
        comparisons = 0;
        int idx = hashFunction(key, m);

        for (const HashEntry& entry : table[idx]) {
            comparisons++;
            if (entry.key == key) {
                return entry.value;
            }
        }
        return -1;
    }

    // Regresa las estadisticas de la tabla hash
    HashStats getStats() const {
        HashStats stats;
        stats.m = m;
        stats.n = n;
        stats.alpha = (m > 0) ? static_cast<double>(n) / m : 0.0;
        stats.emptyBuckets = 0;
        stats.longestChain = 0;
        stats.rehashes = rehashes;

        // Calcular casillas vacias y longitud de la lista mas larga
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