#ifndef Utils_h
#define Utils_h

#include <string>
#include <vector>
#include <cctype>

using namespace std;

// Funciones de utilidad para manejo de cadenas y parsing de datos
inline string trim(const string& s) {
    size_t start = 0;
    // Elimina espacios en blanco al inicio y al final de la cadena
    while (start < s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) {
        start++;
    }
    size_t end = s.size();
    // Elimina espacios en blanco al final de la cadena
    while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r' || s[end - 1] == '\n')) {
        end--;
    }
    return s.substr(start, end - start);
}

// Elimina BOM UTF-8 si esta presente al inicio de la cadena
inline void stripUTF8BOM(string& s) {
    if (s.size() >= 3 &&
        static_cast<unsigned char>(s[0]) == 0xEF &&
        static_cast<unsigned char>(s[1]) == 0xBB &&
        static_cast<unsigned char>(s[2]) == 0xBF) {
        s.erase(0, 3);
    }
}

// Separa por comas conservando campos vacios al final de la linea
inline vector<string> splitCSVLine(const string& line) {
    vector<string> fields;
    string current;
    // Recorre cada caracter de la linea
    for (size_t i = 0; i < line.size(); i++) {
        if (line[i] == ',') {
            fields.push_back(trim(current));
            current.clear();
            
        } 
        else {
            current.push_back(line[i]);
        }
    }
    fields.push_back(trim(current));
    return fields;
}

// Convierte a minusculas y quita caracteres que no estan en UTF-8
inline string normalizeCityName(const string& s) {
    string result;
    for (size_t i = 0; i < s.size(); i++) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        // Manejo de caracteres
        if (c == 0xC3 && i + 1 < s.size()) {
            unsigned char next = static_cast<unsigned char>(s[i + 1]);
            switch (next) {
                case 0x80: case 0x81: case 0x82: case 0x83: case 0x84: case 0x85:
                case 0xA0: case 0xA1: case 0xA2: case 0xA3: case 0xA4: case 0xA5:
                    result.push_back('a'); break;
                case 0x87: case 0xA7:
                    result.push_back('c'); break;
                case 0x88: case 0x89: case 0x8A: case 0x8B:
                case 0xA8: case 0xA9: case 0xAA: case 0xAB:
                    result.push_back('e'); break;
                case 0x8C: case 0x8D: case 0x8E: case 0x8F:
                case 0xAC: case 0xAD: case 0xAE: case 0xAF:
                    result.push_back('i'); break;
                case 0x91: case 0xB1:
                    result.push_back('n'); break;
                case 0x92: case 0x93: case 0x94: case 0x95: case 0x96: case 0x98:
                case 0xB2: case 0xB3: case 0xB4: case 0xB5: case 0xB6: case 0xB8:
                    result.push_back('o'); break;
                case 0x99: case 0x9A: case 0x9B: case 0x9C:
                case 0xB9: case 0xBA: case 0xBB: case 0xBC:
                    result.push_back('u'); break;
                case 0x9D: case 0xBD: case 0xBF:
                    result.push_back('y'); break;
                default:
                    result.push_back(static_cast<char>(c));
                    result.push_back(static_cast<char>(next));
                    break;
            }
            i++; // Saltar segundo byte del caracter UTF-8
        } else {
            result.push_back(static_cast<char>(tolower(c)));
        }
    }
    return result;
}

// Valida formato h:mm y convierte a minutos totales
inline bool parseTimeToMinutes(const string& s, int& minutesOut) {
    size_t colonPos = s.find(':');
    if (colonPos == string::npos || colonPos == 0) return false;
    // No debe haber mas de un ':'
    if (s.find(':', colonPos + 1) != string::npos) return false;

    string hStr = s.substr(0, colonPos);
    string mStr = s.substr(colonPos + 1);

    if (mStr.size() != 2) return false;
    for (char c : hStr) {
        if (!isdigit(static_cast<unsigned char>(c))) return false;
    }
    for (char c : mStr) {
        if (!isdigit(static_cast<unsigned char>(c))) return false;
    }

    int hours = stoi(hStr);
    int mins = stoi(mStr);
    if (mins < 0 || mins > 59) return false;

    minutesOut = hours * 60 + mins;
    return true;
}

// Formatea minutos totales a h:mm (util para imprimir rutas y adyacencias)
inline string formatMinutesToTime(int totalMinutes) {
    int h = totalMinutes / 60;
    int m = totalMinutes % 60;
    return to_string(h) + ":" + (m < 10 ? "0" : "") + to_string(m);
}

// Valida entero que sea positivo y lo convierte a int
inline bool parsePositiveInt(const string& s, int& valueOut) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit(static_cast<unsigned char>(c))) return false;
    }
    try {
        int val = stoi(s);
        if (val <= 0) return false;
        valueOut = val;
        return true;
    } catch (...) {
        return false;
    }
}

#endif