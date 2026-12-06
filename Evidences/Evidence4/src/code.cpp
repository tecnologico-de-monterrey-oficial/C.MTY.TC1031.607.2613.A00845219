#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

#ifdef _WIN32
#include <windows.h>
#endif

#include "../include/HashTable.h"
#include "../include/Graph.h"
#include "../include/Utils.h"

using namespace std;

struct Ruta {
    string origen;
    string destino;
    int trainTime; // minutos -1 si no existe
    int trainDist; // km -1 si no existe
    int carTime;   // minutos -1 si no existe
    int carDist;   // km -1 si no existe
};

struct CityItem {
    int id;
    string norm;
    string orig;
};

struct CityAscCompare {
    bool operator()(const CityItem& a, const CityItem& b) const {
        if (a.norm != b.norm) return a.norm < b.norm;
        return a.orig < b.orig;
    }
};

int getOrAddCity(const string& originalName, const string& normName,
                 HashTable& cityTable, Graph& graph,
                 vector<string>& originalNames, vector<string>& normNames) {
    int comps = 0;
    int id = cityTable.search(normName, comps);
    if (id != -1) {
        return id;
    }
    int newId = graph.addVertex();
    cityTable.insert(normName, newId);
    originalNames.push_back(originalName);
    normNames.push_back(normName);
    return newId;
}

bool edgeExists(const Graph& graph, int u, int v) {
    const vector<Edge>& neighbors = graph.getNeighbors(u);
    for (size_t i = 0; i < neighbors.size(); i++) {
        if (neighbors[i].target == v) {
            return true;
        }
    }
    return false;
}

void imprimirEstadisticasHash(const HashTable& cityTable) {
    HashStats stats = cityTable.getStats();
    cout << "\n--- Estadisticas de la Tabla Hash ---" << endl;
    cout << "Tamano de tabla (m)   : " << stats.m << endl;
    cout << "Elementos (n)         : " << stats.n << endl;
    cout << fixed << setprecision(4);
    cout << "Factor de carga (a)   : " << stats.alpha << endl;
    cout << "Casillas vacias       : " << stats.emptyBuckets << endl;
    cout << "Lista mas larga       : " << stats.longestChain << endl;
    cout << "Numero de rehashes    : " << stats.rehashes << endl;
}

vector<CityItem> obtenerCiudadesOrdenadas(const vector<string>& originalNames,
                                          const vector<string>& normNames,
                                          long long& comparisons) {
    vector<CityItem> items;
    items.reserve(originalNames.size());
    for (size_t i = 0; i < originalNames.size(); i++) {
        items.push_back({static_cast<int>(i), normNames[i], originalNames[i]});
    }
    int maxH = 0;
    return Heap<CityItem, CityAscCompare>::heapSort(items, comparisons, maxH);
}

int pedirCiudadValida(const string& etiqueta, const HashTable& cityTable) {
    while (true) {
        cout << etiqueta << ": ";
        string input;
        if (!getline(cin, input)) return -1;
        string clean = trim(input);
        if (clean.empty()) {
            cout << "Entrada vacia. Intenta de nuevo." << endl;
            continue;
        }
        int comps = 0;
        int id = cityTable.search(normalizeCityName(clean), comps);
        if (id == -1) {
            cout << "La ciudad '" << clean << "' no existe en el grafo. Intenta de nuevo." << endl;
        } else {
            return id;
        }
    }
}

bool cargarDatos(const string& nombreArchivo,
                 vector<Ruta>& rutas,
                 HashTable& cityTable,
                 Graph& graph,
                 vector<string>& originalNames,
                 vector<string>& normNames) {
    vector<string> posiblesRutas = {
        nombreArchivo,
        "../../data/" + nombreArchivo,
        "../data/" + nombreArchivo,
        "data/" + nombreArchivo
    };

    ifstream file;
    string rutaUsada;
    for (size_t i = 0; i < posiblesRutas.size(); i++) {
        file.open(posiblesRutas[i]);
        if (file.is_open()) {
            rutaUsada = posiblesRutas[i];
            break;
        }
        file.clear();
    }

    if (!file.is_open()) {
        cout << "Error: No se pudo abrir el archivo '" << nombreArchivo << "'." << endl;
        return false;
    }

    string line;
    int lineNumber = 0;
    int leidos = 0;
    int validos = 0;
    int descartados = 0;

    if (getline(file, line)) {
        lineNumber = 1;
        stripUTF8BOM(line);
    }

    cout << "--- Renglones descartados ---" << endl;
    while (getline(file, line)) {
        lineNumber++;
        if (trim(line).empty()) {
            leidos++;
            descartados++;
            cout << "Linea " << lineNumber << ": renglon vacio." << endl;
            continue;
        }

        leidos++;
        vector<string> fields = splitCSVLine(line);

        if (fields.size() != 6) {
            descartados++;
            cout << "Linea " << lineNumber << ": numero incorrecto de campos ("
                 << fields.size() << ", se esperaban 6)." << endl;
            continue;
        }

        string cityA = fields[0];
        string cityB = fields[1];
        string trainTimeStr = fields[2];
        string trainDistStr = fields[3];
        string carTimeStr = fields[4];
        string carDistStr = fields[5];

        if (cityA.empty() || cityB.empty()) {
            descartados++;
            cout << "Linea " << lineNumber << ": ciudad de origen o destino vacia." << endl;
            continue;
        }

        string normA = normalizeCityName(cityA);
        string normB = normalizeCityName(cityB);
        if (normA == normB) {
            descartados++;
            cout << "Linea " << lineNumber << ": origen y destino son la misma ciudad ("
                 << cityA << ")." << endl;
            continue;
        }

        bool trainEmpty = trainTimeStr.empty() && trainDistStr.empty();
        bool carEmpty = carTimeStr.empty() && carDistStr.empty();
        if (trainEmpty && carEmpty) {
            descartados++;
            cout << "Linea " << lineNumber << ": sin datos de tren ni de carro ("
                 << cityA << " -> " << cityB << ")." << endl;
            continue;
        }

        int tTime = -1, tDist = -1;
        if (!trainEmpty) {
            if (trainTimeStr.empty() || trainDistStr.empty()) {
                descartados++;
                cout << "Linea " << lineNumber << ": datos de tren incompletos." << endl;
                continue;
            }
            if (!parseTimeToMinutes(trainTimeStr, tTime)) {
                descartados++;
                cout << "Linea " << lineNumber << ": tiempo de tren invalido ('"
                     << trainTimeStr << "')." << endl;
                continue;
            }
            if (!parsePositiveInt(trainDistStr, tDist)) {
                descartados++;
                cout << "Linea " << lineNumber << ": distancia de tren invalida ('"
                     << trainDistStr << "')." << endl;
                continue;
            }
        }

        int cTime = -1, cDist = -1;
        if (!carEmpty) {
            if (carTimeStr.empty() || carDistStr.empty()) {
                descartados++;
                cout << "Linea " << lineNumber << ": datos de carro incompletos." << endl;
                continue;
            }
            if (!parseTimeToMinutes(carTimeStr, cTime)) {
                descartados++;
                cout << "Linea " << lineNumber << ": tiempo de carro invalido ('"
                     << carTimeStr << "')." << endl;
                continue;
            }
            if (!parsePositiveInt(carDistStr, cDist)) {
                descartados++;
                cout << "Linea " << lineNumber << ": distancia de carro invalida ('"
                     << carDistStr << "')." << endl;
                continue;
            }
        }

        int comps = 0;
        int idA = cityTable.search(normA, comps);
        int idB = cityTable.search(normB, comps);
        if (idA != -1 && idB != -1 && edgeExists(graph, idA, idB)) {
            descartados++;
            cout << "Linea " << lineNumber << ": conexion duplicada ("
                 << cityA << " -> " << cityB << ")." << endl;
            continue;
        }

        int u = getOrAddCity(cityA, normA, cityTable, graph, originalNames, normNames);
        int v = getOrAddCity(cityB, normB, cityTable, graph, originalNames, normNames);

        graph.addEdge(u, v, tTime, tDist, cTime, cDist);
        rutas.push_back({cityA, cityB, tTime, tDist, cTime, cDist});
        validos++;
    }

    file.close();

    cout << "\n========================================" << endl;
    cout << "          RESUMEN DE CARGA (B.1)        " << endl;
    cout << "========================================" << endl;
    cout << "Renglones leidos      : " << leidos << endl;
    cout << "Renglones validos     : " << validos << endl;
    cout << "Renglones descartados : " << descartados << endl;
    cout << "Ciudades en el grafo  : " << originalNames.size() << endl;
    imprimirEstadisticasHash(cityTable);

    return true;
}

// Opcion 1: Ciudades en orden alfabetico
void OrdenarCiudades(const vector<string>& originalNames, const vector<string>& normNames) {
    cout << "\n=== 1. Ciudades en orden alfabetico ===" << endl;
    cout << "Antes de ordenar, escribe tu prediccion:" << endl;
    cout << "  - En que posicion aproximada quedaran Malaga y Ostersund?" << endl;
    cout << "  - Que pasaria si compararas los strings originales (bytes UTF-8) sin normalizar?" << endl;
    cout << "Tu prediccion: ";
    string prediccion;
    getline(cin, prediccion);

    long long comparisons = 0;
    vector<CityItem> sorted = obtenerCiudadesOrdenadas(originalNames, normNames, comparisons);

    ofstream out("output602-1.out");
    int posMalaga = -1, posOstersund = -1;
    for (size_t i = 0; i < sorted.size(); i++) {
        out << sorted[i].orig << "\n";
        if (sorted[i].norm == "malaga") posMalaga = static_cast<int>(i) + 1;
        if (sorted[i].norm == "ostersund") posOstersund = static_cast<int>(i) + 1;
    }
    out.close();

    cout << "\nAlgoritmo usado      : Heap Sort (MinHeap propio)" << endl;
    cout << "Numero de ciudades   : " << sorted.size() << endl;
    cout << "Comparaciones        : " << comparisons << endl;
    cout << "Posicion de Malaga   : " << posMalaga << endl;
    cout << "Posicion de Ostersund: " << posOstersund << endl;
    cout << "Archivo generado     : output602-1.out" << endl;
}

// Opcion 2: Lista de adyacencias ordenada
void ListaAdyacencias(const Graph& graph,
                             const HashTable& cityTable,
                             const vector<string>& originalNames,
                             const vector<string>& normNames) {
    cout << "\n=== 2. Lista de adyacencias ===" << endl;
    long long comps = 0;
    vector<CityItem> sortedCities = obtenerCiudadesOrdenadas(originalNames, normNames, comps);

    ofstream out("output602-2.out");
    for (size_t i = 0; i < sortedCities.size(); i++) {
        int u = sortedCities[i].id;
        const vector<Edge>& neighbors = graph.getNeighbors(u);

        string line = originalNames[u] + " -> ";
        if (neighbors.empty()) {
            line += "-";
        } else {
            for (size_t j = 0; j < neighbors.size(); j++) {
                const Edge& e = neighbors[j];
                if (j > 0) line += ", ";
                line += originalNames[e.target] + " (tren ";
                if (e.trainTime >= 0 && e.trainDist >= 0) {
                    line += formatMinutesToTime(e.trainTime) + " " + to_string(e.trainDist) + " km";
                } else {
                    line += "-";
                }
                line += " | carro ";
                if (e.carTime >= 0 && e.carDist >= 0) {
                    line += formatMinutesToTime(e.carTime) + " " + to_string(e.carDist) + " km";
                } else {
                    line += "-";
                }
                line += ")";
            }
        }
        out << line << "\n";
    }
    out.close();

    cout << "Archivo generado: output602-2.out (" << sortedCities.size() << " ciudades)." << endl;
    imprimirEstadisticasHash(cityTable);
}

// Opcion 3: Recorridos del grafo (BFS y DFS)
void Recorridos(const Graph& graph,
                       const HashTable& cityTable,
                       const vector<string>& originalNames,
                       const vector<string>& normNames) {
    cout << "\n=== 3. Recorridos del grafo (BFS y DFS) ===" << endl;
    int startId = pedirCiudadValida("Ciudad de inicio", cityTable);
    if (startId == -1) return;

    vector<int> levels;
    vector<int> bfsOrder = graph.bfs(startId, levels);

    cout << "\n--- BFS desde " << originalNames[startId] << " ---" << endl;
    for (size_t i = 0; i < bfsOrder.size(); i++) {
        int u = bfsOrder[i];
        cout << "  Nivel " << levels[u] << ": " << originalNames[u] << endl;
    }

    vector<int> dfsOrder = graph.dfs(startId);

    cout << "\n--- DFS (preorden) desde " << originalNames[startId] << " ---" << endl;
    for (size_t i = 0; i < dfsOrder.size(); i++) {
        int u = dfsOrder[i];
        cout << "  " << (i + 1) << ". " << originalNames[u] << endl;
    }

    vector<bool> visited(originalNames.size(), false);
    for (size_t i = 0; i < bfsOrder.size(); i++) {
        visited[bfsOrder[i]] = true;
    }
    long long comps = 0;
    vector<CityItem> sortedCities = obtenerCiudadesOrdenadas(originalNames, normNames, comps);
    string noAlcanzables = "No alcanzables: ";
    bool firstUnreachable = true;
    for (size_t i = 0; i < sortedCities.size(); i++) {
        if (!visited[sortedCities[i].id]) {
            if (!firstUnreachable) noAlcanzables += ", ";
            noAlcanzables += sortedCities[i].orig;
            firstUnreachable = false;
        }
    }
    if (firstUnreachable) noAlcanzables += "-";

    ofstream outBFS("output602-3.out");
    for (size_t i = 0; i < bfsOrder.size(); i++) {
        outBFS << originalNames[bfsOrder[i]] << "\n";
    }
    outBFS << noAlcanzables << "\n";
    outBFS.close();

    ofstream outDFS("output602-4.out");
    for (size_t i = 0; i < dfsOrder.size(); i++) {
        outDFS << originalNames[dfsOrder[i]] << "\n";
    }
    outDFS << noAlcanzables << "\n";
    outDFS.close();

    cout << "\n" << noAlcanzables << endl;
    cout << "Archivos generados: output602-3.out (BFS) y output602-4.out (DFS)." << endl;
}

// Auxiliar para reconstruir la ruta desde el vector parent
vector<int> reconstruirRuta(int orig, int dest, const vector<int>& parent) {
    vector<int> rev;
    int curr = dest;
    while (curr != -1) {
        rev.push_back(curr);
        if (curr == orig) break;
        curr = parent[curr];
    }
    if (rev.empty() || rev.back() != orig) {
        return {};
    }
    vector<int> path;
    path.reserve(rev.size());
    for (int i = static_cast<int>(rev.size()) - 1; i >= 0; i--) {
        path.push_back(rev[i]);
    }
    return path;
}

// Auxiliar para imprimir un resultado de Dijkstra (tren o carro, km o tiempo)
vector<int> mostrarResultadoDijkstra(const string& titulo,
                                     const string& nombreMedio,
                                     const Graph& graph,
                                     const vector<string>& originalNames,
                                     int orig, int dest,
                                     Medio medio,
                                     const DijkstraResult& res) {
    const int INF = numeric_limits<int>::max();
    cout << "\n[" << titulo << "]" << endl;

    if (res.dist[dest] == INF) {
        cout << "  No hay ruta en " << nombreMedio << " de "
             << originalNames[orig] << " a " << originalNames[dest] << "." << endl;
        cout << "  Contadores -> push: " << res.pushes
             << " | pop: " << res.pops
             << " | pop descartados: " << res.discardedPops
             << " | relajaciones: " << res.relaxations << endl;
        return {};
    }

    vector<int> path = reconstruirRuta(orig, dest, res.parent);
    int totalKm = 0;
    int totalMin = 0;

    for (size_t i = 0; i + 1 < path.size(); i++) {
        int u = path[i];
        int v = path[i + 1];
        const vector<Edge>& neighbors = graph.getNeighbors(u);
        for (size_t j = 0; j < neighbors.size(); j++) {
            if (neighbors[j].target == v) {
                if (medio == Medio::TREN) {
                    totalKm += neighbors[j].trainDist;
                    totalMin += neighbors[j].trainTime;
                } else {
                    totalKm += neighbors[j].carDist;
                    totalMin += neighbors[j].carTime;
                }
                break;
            }
        }
    }

    cout << "  Ruta        : ";
    for (size_t i = 0; i < path.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << originalNames[path[i]];
    }
    cout << endl;
    cout << "  Distancia   : " << totalKm << " km" << endl;
    cout << "  Tiempo      : " << formatMinutesToTime(totalMin) << " (" << totalMin << " min)" << endl;
    cout << "  Tramos      : " << (path.size() - 1) << endl;
    cout << "  Contadores  : push=" << res.pushes
         << " | pop=" << res.pops
         << " | pop descartados=" << res.discardedPops
         << " | relajaciones=" << res.relaxations << endl;

    return path;
}

// Opcion 4: Rutas entre dos ciudades (4 corridas de Dijkstra)
void RutasEntreCiudades(const Graph& graph,
                               const HashTable& cityTable,
                               const vector<string>& originalNames) {
    cout << "\n=== 4. Rutas entre dos ciudades (Dijkstra) ===" << endl;
    int origId = pedirCiudadValida("Ciudad de origen", cityTable);
    if (origId == -1) return;

    int destId = pedirCiudadValida("Ciudad de destino", cityTable);
    if (destId == -1) return;

    if (origId == destId) {
        cout << "Aviso: La ciudad de origen y destino son la misma ("
             << originalNames[origId] << "). Distancia: 0 km, Tiempo: 0:00." << endl;
        return;
    }

    cout << "\nAntes de calcular, escribe tu prediccion:" << endl;
    cout << "  - La ruta mas corta y la mas rapida seran la misma?" << endl;
    cout << "  - Sera mas rapido el tren o el carro?" << endl;
    cout << "Tu prediccion: ";
    string prediccion;
    getline(cin, prediccion);

    cout << "\n============================================================" << endl;
    cout << "  RESULTADOS: " << originalNames[origId] << " -> " << originalNames[destId] << endl;
    cout << "============================================================" << endl;

    // 1 y 2: Tren
    DijkstraResult trenKm = graph.dijkstra(origId, Medio::TREN, Metrica::DISTANCIA);
    DijkstraResult trenTiempo = graph.dijkstra(origId, Medio::TREN, Metrica::TIEMPO);

    vector<int> pathTrenKm = mostrarResultadoDijkstra(
        "TREN - km", "tren", graph, originalNames, origId, destId, Medio::TREN, trenKm);
    vector<int> pathTrenTiempo = mostrarResultadoDijkstra(
        "TREN - tiempo", "tren", graph, originalNames, origId, destId, Medio::TREN, trenTiempo);

    if (!pathTrenKm.empty() && !pathTrenTiempo.empty()) {
        if (pathTrenKm != pathTrenTiempo) {
            cout << "\n  En TREN, la ruta mas corta (km) y la mas rapida (tiempo) SON DIFERENTES." << endl;
        } else {
            cout << "\n  En TREN, la ruta mas corta y la mas rapida son la misma." << endl;
        }
    }

    // 3 y 4: Carro
    DijkstraResult carroKm = graph.dijkstra(origId, Medio::CARRO, Metrica::DISTANCIA);
    DijkstraResult carroTiempo = graph.dijkstra(origId, Medio::CARRO, Metrica::TIEMPO);

    vector<int> pathCarroKm = mostrarResultadoDijkstra(
        "CARRO - km", "carro", graph, originalNames, origId, destId, Medio::CARRO, carroKm);
    vector<int> pathCarroTiempo = mostrarResultadoDijkstra(
        "CARRO - tiempo", "carro", graph, originalNames, origId, destId, Medio::CARRO, carroTiempo);

    if (!pathCarroKm.empty() && !pathCarroTiempo.empty()) {
        if (pathCarroKm != pathCarroTiempo) {
            cout << "\n  En CARRO, la ruta mas corta (km) y la mas rapida (tiempo) SON DIFERENTES." << endl;
        } else {
            cout << "\n  En CARRO, la ruta mas corta y la mas rapida son la misma." << endl;
        }
    }
}

// Opcion 5 (B.3): Experimento comparativo de funciones hash
void ExperimentoHash(const vector<string>& normNames) {
    cout << "\n=== 5. Experimento: Que tan importante es la funcion hash? ===" << endl;
    cout << "Antes de correrlo, escribe tu prediccion:" << endl;
    cout << "  - Cual sera la lista mas larga con la funcion polinomial vs. primer caracter mod m?" << endl;
    cout << "Tu prediccion: ";
    string prediccion;
    getline(cin, prediccion);

    HashTable tablaPolinomial(11, HashMode::POLINOMIAL);
    HashTable tablaPrimerChar(11, HashMode::PRIMER_CARACTER);

    for (size_t i = 0; i < normNames.size(); i++) {
        tablaPolinomial.insert(normNames[i], static_cast<int>(i));
        tablaPrimerChar.insert(normNames[i], static_cast<int>(i));
    }

    long long totalCompsPoli = 0;
    long long totalCompsPrimer = 0;
    for (size_t i = 0; i < normNames.size(); i++) {
        int c1 = 0, c2 = 0;
        tablaPolinomial.search(normNames[i], c1);
        tablaPrimerChar.search(normNames[i], c2);
        totalCompsPoli += c1;
        totalCompsPrimer += c2;
    }

    double avgPoli = normNames.empty() ? 0.0 : static_cast<double>(totalCompsPoli) / normNames.size();
    double avgPrimer = normNames.empty() ? 0.0 : static_cast<double>(totalCompsPrimer) / normNames.size();

    HashStats s1 = tablaPolinomial.getStats();
    HashStats s2 = tablaPrimerChar.getStats();

    cout << "\n------------------------------------------------------------------" << endl;
    cout << left << setw(28) << "Metrica"
         << setw(19) << "Polinomial (b=31)"
         << setw(19) << "Primer char mod m" << endl;
    cout << "------------------------------------------------------------------" << endl;
    cout << fixed << setprecision(4);
    cout << left << setw(28) << "m final"                  << setw(19) << s1.m             << setw(19) << s2.m << endl;
    cout << left << setw(28) << "Elementos (n)"            << setw(19) << s1.n             << setw(19) << s2.n << endl;
    cout << left << setw(28) << "Factor de carga (alpha)"  << setw(19) << s1.alpha         << setw(19) << s2.alpha << endl;
    cout << left << setw(28) << "Casillas vacias"          << setw(19) << s1.emptyBuckets  << setw(19) << s2.emptyBuckets << endl;
    cout << left << setw(28) << "Lista mas larga"          << setw(19) << s1.longestChain  << setw(19) << s2.longestChain << endl;
    cout << left << setw(28) << "Numero de rehashes"       << setw(19) << s1.rehashes      << setw(19) << s2.rehashes << endl;
    cout << left << setw(28) << "Prom. comps. busqueda"    << setw(19) << avgPoli          << setw(19) << avgPrimer << endl;
    cout << "------------------------------------------------------------------" << endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    vector<Ruta> rutas;
    HashTable cityTable;
    Graph graph;
    vector<string> originalNames;
    vector<string> normNames;

    if (!cargarDatos("EuropeCities2026.csv", rutas, cityTable, graph, originalNames, normNames)) {
        return 1;
    }

    // Ordenar vecinos alfabeticamente para Op. 2 y Op. 3
    graph.sortAdjacencyLists(normNames, originalNames);

    int opcion = 0;
    while (opcion != 6) {
        cout << "\n========================================" << endl;
        cout << "             MENU PRINCIPAL             " << endl;
        cout << "========================================" << endl;
        cout << "1. Ciudades en orden alfabetico" << endl;
        cout << "2. Lista de adyacencias" << endl;
        cout << "3. Recorridos del grafo (BFS y DFS)" << endl;
        cout << "4. Rutas entre dos ciudades (Dijkstra)" << endl;
        cout << "5. Experimento: funcion hash" << endl;
        cout << "6. Salir" << endl;
        cout << "Selecciona una opcion: ";

        string entrada;
        if (!getline(cin, entrada)) break;
        entrada = trim(entrada);

        if (entrada == "1") {
            opcion = 1;
            OrdenarCiudades(originalNames, normNames);
        } else if (entrada == "2") {
            opcion = 2;
            ListaAdyacencias(graph, cityTable, originalNames, normNames);
        } else if (entrada == "3") {
            opcion = 3;
            Recorridos(graph, cityTable, originalNames, normNames);
        } else if (entrada == "4") {
            opcion = 4;
            RutasEntreCiudades(graph, cityTable, originalNames);
        } else if (entrada == "5") {
            opcion = 5;
            ExperimentoHash(normNames);
        } else if (entrada == "6") {
            opcion = 6;
            cout << "Saliendo del programa..." << endl;
        } else {
            cout << "Opcion invalida. Ingresa un numero del 1 al 6." << endl;
        }
    }

    return 0;
}