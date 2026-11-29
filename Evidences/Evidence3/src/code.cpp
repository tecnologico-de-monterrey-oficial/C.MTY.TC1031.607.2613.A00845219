#include <iostream>
#include <fstream>          // Leer archivo
#include <sstream>          // Stringstream para parsear
#include <string>
#include <vector>
#include <map>              // Este se uso para mapear el json y validacion
#include <cstdint>          // Para la conversion de IP a 32 bits
#include <cctype>           // Para isdigit y isspace
#include <iomanip>
#include <chrono>
#include <cmath>
#include <functional>       // Sirve para greater y less

#include "../include/BST.h"
#include "../include/Heap.h"

using namespace std;

// Clase para almacenar logs del json
struct Registro {
    string month;
    int day = 0;
    int year = 0;
    string time;
    string ip;
    string message;

    // derivados para validar y ordenar
    int monthNum = 0;
    uint32_t ipNum = 0;      // IP en entero de 32 bits (ideal para ordenar/BST)
    long long fechaKey = 0;  // Formato YYYYMMDDHHMMSS

    bool operator<(const Registro& other) const {
        if (ipNum != other.ipNum) return ipNum < other.ipNum;
        if (fechaKey != other.fechaKey) return fechaKey < other.fechaKey;
        return message < other.message;
    }
    bool operator>(const Registro& other) const {
        return other < *this;
    }
};

struct RegistroInvalido {
    int posicion;   // Indice 1-based del objeto en el archivo
    string motivo;
};

// Funciones para validar datos de entrada del log
int mesANumero(const string& m) {
    if (m == "Jan") return 1;  
    if (m == "Feb") return 2;
    if (m == "Mar") return 3;  
    if (m == "Apr") return 4;
    if (m == "May") return 5;  
    if (m == "Jun") return 6;
    if (m == "Jul") return 7;  
    if (m == "Aug") return 8;
    if (m == "Sep") return 9;  
    if (m == "Oct") return 10;
    if (m == "Nov") return 11; 
    if (m == "Dec") return 12;
    return 0;
}

bool Bisiesto(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int diasEnMes(int mes, int year) {
    if (mes == 1 || mes == 3 || mes == 5 || mes == 7 || mes == 8 || mes == 10 || mes == 12) {
        return 31;
    } 
    else if (mes == 4 || mes == 6 || mes == 9 || mes == 11) {
        return 30;
    } 
    else if (mes == 2) {
        if (Bisiesto(year)) {
            return 29;
        } 
        else {
            return 28;
        }
    } 
    else {
        return 0;
    }
}

bool validarHora(const string& t, int& hh, int& mm, int& ss) {
    if (t.size() != 8 || t[2] != ':' || t[5] != ':') {
    return false;
    }
    for (int i : {0, 1, 3, 4, 6, 7}) {
        if (!isdigit(static_cast<unsigned char>(t[i]))) 
        return false;
    }
    hh = stoi(t.substr(0, 2));
    mm = stoi(t.substr(3, 2));
    ss = stoi(t.substr(6, 2));
    return (hh >= 0 && hh <= 23) && (mm >= 0 && mm <= 59) && (ss >= 0 && ss <= 59);
}

bool validarYConvertirIP(const string& ip, uint32_t& ipOut) {
    stringstream ss(ip);
    string segmento;
    int octetos = 0;
    uint32_t resultado = 0;

    while (getline(ss, segmento, '.')) {
        if (segmento.empty() || segmento.size() > 3) {
            return false;
        }
        for (char c : segmento) {
            if (!isdigit(static_cast<unsigned char>(c))) return false;
        }
        int val = stoi(segmento);
        if (val < 0 || val > 255) return false;
        resultado = (resultado << 8) | static_cast<uint32_t>(val);
        octetos++;
    }
    // Evita aceptar IPs que terminen en punto, ej. "10.0.0.1."
    if (octetos != 4 || ip.back() == '.') return false;
    ipOut = resultado;
    return true;
}

string uint32ToIP(uint32_t ip) {
    return to_string((ip >> 24) & 0xFF) + "." +
           to_string((ip >> 16) & 0xFF) + "." +
           to_string((ip >> 8) & 0xFF) + "." +
           to_string(ip & 0xFF);
}

bool esSoloEspacios(const string& s) {
    for (char c : s) {
        if (!isspace(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

// parsear el json, osea leer el texto que no tiene formato y mapearlo para que sea mas facil de leer y validar
map<string, pair<string, bool>> parsearObjetoJSON(const string& obj) {
    // mapa: clave -> {valor, esString}
    map<string, pair<string, bool>> campos;
    size_t i = 0, n = obj.size();

    auto saltarEspacios = [&]() {
        while (i < n && isspace(static_cast<unsigned char>(obj[i]))) i++;
    };

    // ciclo para encontrar el valor de cada campo sea string o numero
    while (i < n) {
        // Buscar el inicio con ...
        while (i < n && obj[i] != '"') i++;
        if (i >= n) break;
        i++; // saltar primera comilla doble
        string clave;
        while (i < n && obj[i] != '"') clave += obj[i++];
        if (i >= n) break;
        i++; // saltar ultima comilla doble

        // Buscar dos puntos :
        saltarEspacios();
        if (i >= n || obj[i] != ':') break;
        i++;
        saltarEspacios();
        if (i >= n) break;

        // Leer el valor que puede ser un string o un numero
        if (obj[i] == '"') {
            i++; // saltar primeraas "
            string valor;
            while (i < n && obj[i] != '"') {
                if (obj[i] == '\\' && i + 1 < n) {
                    i++;
                }
                valor += obj[i++];
            }
            if (i < n) {
                i++;  // saltar ultima "
            }
            campos[clave] = {valor, true};
        }
        else {
            string valor;
            while (i < n && obj[i] != ',' && obj[i] != '}' && !isspace(static_cast<unsigned char>(obj[i]))) {
                valor += obj[i++];
            }
            campos[clave] = {valor, false};
        }
    }
    return campos;
}

bool validarEntero(const string& s, int& out) {
    size_t idx = 0;
    if (s.empty()) {
        return false;
    }
    if (s[0] == '-') {
        idx = 1;
    }
    if (idx == s.size()) {
        return false;
    }
    for (; idx < s.size(); idx++) {
        if (!isdigit(static_cast<unsigned char>(s[idx]))) return false;
    }
    try {
        out = stoi(s);
        return true;
    } 
    catch (...) {
        return false;
    }
}

// Construccion del BST
// funcion para cargar el archivo y verificar logs
bool cargarYValidarJSON(
    const string& nombreArchivo,
    vector<Registro>& registrosValidos,
    vector<RegistroInvalido>& invalidos,
    BST<uint32_t>& bstIPs,
    int& totalLeidos
) {
    vector<string> posiblesRutas = {
        nombreArchivo,
        "data/" + nombreArchivo,
        "../data/" + nombreArchivo,
        "../" + nombreArchivo,
        "../../data/" + nombreArchivo
    };

    ifstream archivo;
    string rutaExitosa;
    for (const auto& ruta : posiblesRutas) {
        archivo.open(ruta);
        if (archivo.is_open()) {
            rutaExitosa = ruta;
            break;
        }
        archivo.clear();
    }

    if (!archivo.is_open()) {
        cout << "Error: No se pudo abrir '" << nombreArchivo << "'.\n";
        return false;
    }

    // exito
    cout << "Archivo cargado desde: " << rutaExitosa << "\n";

    // Leer contenido completo para soportar objetos en una o varias lineas
    stringstream buffer;
    buffer << archivo.rdbuf();
    string contenido = buffer.str();
    archivo.close();
    totalLeidos = 0;
    bool dentroDeComillas = false;
    bool dentroDeObjeto = false;
    string objetoActual;

    for (size_t i = 0; i < contenido.size(); i++) {
        char c = contenido[i];

        if (c == '"' && (i == 0 || contenido[i - 1] != '\\')) {
            dentroDeComillas = !dentroDeComillas;
        }
        if (!dentroDeComillas && c == '{') {
            dentroDeObjeto = true;
            objetoActual.clear();
            objetoActual += c;
            continue;
        }
        if (dentroDeObjeto) {
            objetoActual += c;
            if (!dentroDeComillas && c == '}') {
                dentroDeObjeto = false;
                totalLeidos++;

                auto campos = parsearObjetoJSON(objetoActual);

                // Validar campos
                vector<string> requeridos = {"month", "day", "year", "time", "ip", "message"};
                string faltante;
                for (const auto& req : requeridos) {
                    if (campos.find(req) == campos.end()) {
                        faltante = req;
                        break;
                    }
                }
                if (!faltante.empty()) {
                    invalidos.push_back({totalLeidos, "Falta el campo '" + faltante + "'"});
                    continue;
                }

                // creacion del registro
                Registro reg;
                reg.month = campos["month"].first;
                reg.time = campos["time"].first;
                reg.ip = campos["ip"].first;
                reg.message = campos["message"].first;

                // checar mes
                reg.monthNum = mesANumero(reg.month);
                if (reg.monthNum == 0) {
                    invalidos.push_back({totalLeidos, "Mes invalido: '" + reg.month + "'"});
                    continue;
                }
                // checar año y dia
                if (!validarEntero(campos["year"].first, reg.year) || reg.year < 1) {
                    invalidos.push_back({totalLeidos, "Anio invalido: '" + campos["year"].first + "'"});
                    continue;
                }
                if (!validarEntero(campos["day"].first, reg.day) ||
                    reg.day < 1 || reg.day > diasEnMes(reg.monthNum, reg.year)) {
                    invalidos.push_back({totalLeidos, "Dia invalido (" + campos["day"].first + ") para " + reg.month + " " + to_string(reg.year)});
                    continue;
                }
                // checar hora
                int hh = 0, mm = 0, ss = 0;
                if (!validarHora(reg.time, hh, mm, ss)) {
                    invalidos.push_back({totalLeidos, "Hora fuera de rango o formato invalido: '" + reg.time + "'"});
                    continue;
                }
                // verificar ip 
                if (!validarYConvertirIP(reg.ip, reg.ipNum)) {
                    invalidos.push_back({totalLeidos, "IP invalida: '" + reg.ip + "'"});
                    continue;
                }
                // ver que el mensaje no este vacio
                if (reg.message.empty() || esSoloEspacios(reg.message)) {
                    invalidos.push_back({totalLeidos, "Mensaje vacio"});
                    continue;
                }

                // calcular fechaKey para ordenar
                reg.fechaKey = static_cast<long long>(reg.year) * 10000000000LL +
                               static_cast<long long>(reg.monthNum) * 100000000LL +
                               static_cast<long long>(reg.day) * 1000000LL +
                               static_cast<long long>(hh) * 10000LL +
                               static_cast<long long>(mm) * 100LL +
                               static_cast<long long>(ss);

                // agregar registro valido y a BST
                registrosValidos.push_back(reg);
                bstIPs.insert(reg.ipNum);
            }
        }
    }
    return true;
}

// Funciones para main

// Lee una opcion segura del usuario entre minVal y maxVal con validacion de entrada
int leerOpcionSegura(const string& mensaje, int minVal, int maxVal) {
    string linea;
    int valor = 0;

    while (true) {
        cout << mensaje;
        if (!getline(cin, linea)) {
            cin.clear();
            continue;
        }
        // Quita espacios al inicio y final
        size_t inicio = linea.find_first_not_of(" \t\r\n");
        if (inicio == string::npos) {
            cout << "Error. Entrada vacia. Ingresa un numero entre " << minVal << " y " << maxVal << ".\n";
            continue;
        }
        size_t fin = linea.find_last_not_of(" \t\r\n");
        string limpia = linea.substr(inicio, fin - inicio + 1);

        if (validarEntero(limpia, valor) && valor >= minVal && valor <= maxVal) {
            return valor;
        } else {
            cout << "Error. Opcion invalida. Ingresa un numero entre " << minVal << " y " << maxVal << ".\n";
        }
    }
}

// Guarda el vector de registros en un archivo de salida
bool guardarArchivoSalida(const string& nombreArchivo, const vector<Registro>& lista) {
    ofstream salida(nombreArchivo);
    if (!salida.is_open()) {
        cout << "Error. No se pudo crear el archivo '" << nombreArchivo << "'.\n";
        return false;
    }
    for (size_t i = 0; i < lista.size(); i++) {
        salida << lista[i].month << " " << lista[i].day << " " << lista[i].year << " "
               << lista[i].time << " " << lista[i].ip << " " << lista[i].message << "\n";
    }
    salida.close();
    return true;
}

// pide prediccion al usuario
int pedirPrediccion() {
    cout << "\nResponde la siguiente pregunta:\n";
    cout << "Si el archivo tuviera el DOBLE de registros, como creceria el numero de comparaciones?\n";
    cout << "  1. Aproximadamente igual\n";
    cout << "  2. Aproximadamente el doble\n";
    cout << "  3. Aproximadamente un poco mas del doble\n";
    cout << "  4. Aproximadamente cuatro veces\n";
    return leerOpcionSegura("Tu prediccion: ", 1, 4);
}

// Respuesta a la prediccion del usuario
void evaluarPrediccion(int prediccion) {
    if (prediccion == 3) {
        cout << "Prediccion: CORRECTA. Heap Sort O(n log n). Al duplicar n las comparaciones crecen un poco mas del doble.\n";
    } else {
        cout << "Prediccion: NO COINCIDIO. Heap Sort tiene complejidad O(n log n).\n";
    }
}

// Maxheap mayor a menor
void MaxHeap(const vector<Registro>& registros) {
    if (registros.empty()) {
        cout << "No hay registros validos para ordenar.\n";
        return;
    }
    int prediccion = pedirPrediccion();

    long long comparaciones = 0;
    int alturaHeap = 0;

    auto inicio = chrono::high_resolution_clock::now();     // medir tiempo de ejecucion
    // Ordenar de mayor a menor usando MaxHeap
    vector<Registro> ordenados = Heap<Registro, greater<Registro>>::heapSort(registros, comparaciones, alturaHeap);
    auto fin = chrono::high_resolution_clock::now(); // fin de tiempo
    auto tiempoMs = chrono::duration_cast<chrono::milliseconds>(fin - inicio).count();
    // Guardar resultados en archivo
    if (guardarArchivoSalida("output608-1.out", ordenados)) {
        cout << "\n--- Resultados Ordenamiento Descendente (MaxHeap) ---\n";
        cout << "Archivo generado      : output608-1.out\n";
        cout << "Tiempo de ejecucion   : " << tiempoMs << " ms\n";
        cout << "Comparaciones totales : " << comparaciones << "\n";
        cout << "Altura del MaxHeap    : " << alturaHeap << "\n";
        evaluarPrediccion(prediccion);
    }
}

// Minjheap menor a mayor
void MinHeap(const vector<Registro>& registros) {
    if (registros.empty()) {
        cout << "No hay registros validos para ordenar.\n";
        return;
    }
    int prediccion = pedirPrediccion();

    long long comparaciones = 0;
    int alturaHeap = 0;

    auto inicio = chrono::high_resolution_clock::now();
    vector<Registro> ordenados = Heap<Registro, less<Registro>>::heapSort(registros, comparaciones, alturaHeap);
    auto fin = chrono::high_resolution_clock::now();
    auto tiempoMs = chrono::duration_cast<chrono::milliseconds>(fin - inicio).count();

    if (guardarArchivoSalida("output608-2.out", ordenados)) {
        cout << "\n--- Resultados Ordenamiento Ascendente (MinHeap) ---\n";
        cout << "Archivo generado      : output608-2.out\n";
        cout << "Tiempo de ejecucion   : " << tiempoMs << " ms\n";
        cout << "Comparaciones totales : " << comparaciones << "\n";
        cout << "Altura del MinHeap    : " << alturaHeap << "\n";
        evaluarPrediccion(prediccion);
    }
}

// Comparador para Top 10: mayor conteo primero; en empate, menor IP numericamente
struct ComparadorTopIP {
    bool operator()(const pair<uint32_t, int>& a, const pair<uint32_t, int>& b) const {
        if (a.second != b.second) {
            return a.second > b.second; // Mas registros tiene mayor prioridad
        }
        return a.first < b.first; // En empate, IP menor va primero
    }
};

// encontrar las 10 IPs con mas registros
void Top10IPs(BST<uint32_t>& bstIPs) {
    if (bstIPs.size() == 0) {
        cout << "El BST de IPs esta vacio.\n";
        return;
    }

    // Obtener todas las IPs y sus conteos de menos a mas
    vector<pair<uint32_t, int>> todasLasIPs = bstIPs.inOrder();
    Heap<pair<uint32_t, int>, ComparadorTopIP> maxHeapIPs;

    // Insertar todas las IPs en el maxHeap
    for (size_t i = 0; i < todasLasIPs.size(); i++) {
        maxHeapIPs.push(todasLasIPs[i]);
    }

    cout << "\n--- Top 10 IPs con mas registros ---\n";
    int limite = (maxHeapIPs.size() < 10) ? maxHeapIPs.size() : 10;
    int conteoLugar10 = -1;

    // aqui ya se muestra el top 10 Ips
    for (int lugar = 1; lugar <= limite; lugar++) {
        pair<uint32_t, int> actual = maxHeapIPs.pop();
        cout << setw(2) << lugar << ". " << setw(16) << left << uint32ToIP(actual.first)
             << right << " -> " << actual.second << " registros\n";
        if (lugar == 10) {
            conteoLugar10 = actual.second;
        }
    }

    // Verificar si hubo empate justo en el lugar 10
    if (limite == 10 && !maxHeapIPs.empty()) {
        int empatadosFuera = 0;
        while (!maxHeapIPs.empty() && maxHeapIPs.top().second == conteoLugar10) {
            maxHeapIPs.pop();
            empatadosFuera++;
        }
        if (empatadosFuera > 0) {
            cout << "\n Hay " << empatadosFuera << " IPs mas con " << conteoLugar10
                 << " registros fuera del top 10.\n";
        }
    }
}

// Buscar una IP en el BST
void BuscarIP(BST<uint32_t>& bstIPs) {
    if (bstIPs.size() == 0) {
        cout << "El BST de IPs esta vacio.\n";
        return;
    }

    string ipBuscada;
    uint32_t ipNum = 0;

    // pedimos al usuario la IP a buscar
    while (true) {
        cout << "\nIngresa la IP a buscar (ejemplo: localhost 127.0.0.1): ";
        if (!getline(cin, ipBuscada)) {
            cin.clear();
            continue;
        }
        size_t inicio = ipBuscada.find_first_not_of(" \t\r\n");
        if (inicio == string::npos) {       // si la cadena es vacia o solo espacios
            cout << "Error. La IP no puede estar vacia.\n";
            continue;
        }
        size_t fin = ipBuscada.find_last_not_of(" \t\r\n");
        ipBuscada = ipBuscada.substr(inicio, fin - inicio + 1);

        if (validarYConvertirIP(ipBuscada, ipNum)) {        // IP OK
            break;
        } else {
            cout << "Error. IP no valida. Una IP se conforma de 4 octetos de 0 al 255 (como localhost).\n";
        }
    }

    pair<int, int> resultado = bstIPs.search(ipNum);
    int apariciones = resultado.first;
    int comparaciones = resultado.second;
    int n = bstIPs.size();
    int alturaBST = bstIPs.height();
    int alturaIdeal = (n > 0) ? static_cast<int>(ceil(log2(n))) : 0;

    // ordenar y mostrar resultados
    cout << "\n--- Resultado de Busqueda en BST ---\n";
    if (apariciones > 0) {
        cout << "La IP " << ipBuscada << " aparece " << apariciones << " veces en el archivo.\n";
    } else {
        cout << "No hay registros para la IP " << ipBuscada << ".\n";
    }
    cout << "Comparaciones realizadas : " << comparaciones << "\n";
    cout << "Altura actual del BST    : " << alturaBST << "\n";
    cout << "Altura ideal: " << alturaIdeal << " (con n = " << n << " IPs distintas)\n";
}


// main de validacion y menu de opciones 
int main() {
    vector<Registro> registros;
    vector<RegistroInvalido> invalidos;
    BST<uint32_t> bstIPs;
    int totalLeidos;
    if (!cargarYValidarJSON("log607-3.json", registros, invalidos, bstIPs, totalLeidos)) {
        return 1;
    }

    cout << "\n========================================\n";
    cout << "     RESUMEN DE LECTURA Y VALIDACION    \n";
    cout << "========================================\n";
    cout << "Total de registros leidos : " << totalLeidos << "\n";
    cout << "Registros validos         : " << registros.size() << "\n";
    cout << "Registros invalidos       : " << invalidos.size() << "\n";
    cout << "IPs unicas en el BST      : " << bstIPs.size() << " (altura: " << bstIPs.height() << ")\n";

    if (!invalidos.empty()) {
        cout << "\n--- Lista de registros invalidos ---\n";
        for (const auto& inv : invalidos) {
            cout << "Posicion #" << inv.posicion << " -> " << inv.motivo << "\n";
        }
    }

    // Menu de opciones
    int opt = 0;
    while (opt != 5) {
        cout << "\n========================================\n";
        cout << "            MENU INTERACTIVO            \n";
        cout << "========================================\n";
        cout << "1. Ordenar de mayor a menor (MaxHeap)\n";
        cout << "2. Ordenar de menor a mayor (MinHeap)\n";
        cout << "3. Top 10 de IPs con mas registros\n";
        cout << "4. Busqueda por IP con BST\n";
        cout << "5. Salir\n";

        opt = leerOpcionSegura("Selecciona una opcion: ", 1, 5);

        if (opt == 1) {
            MaxHeap(registros);
        } else if (opt == 2) {
            MinHeap(registros);
        } else if (opt == 3) {
            Top10IPs(bstIPs);
        } else if (opt == 4) {
            BuscarIP(bstIPs);
        } else if (opt == 5) {
            cout << "Saliendo del programa...\n";
        }
    }

    return 0;
}