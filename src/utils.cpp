#include "utils.hpp"

#include <iostream>
#include <limits>
#include <vector>
#include <unordered_map>

#include "graph.hpp"
#include "lists.hpp"
#include "systemio.hpp"

using namespace std;


/*

░█▀█░█░█░█░█░░░█▀▀░█░█░█▀█░█▀▀░▀█▀░▀█▀░█▀█░█▀█░█▀▀
░█▀█░█░█░▄▀▄░░░█▀▀░█░█░█░█░█░░░░█░░░█░░█░█░█░█░▀▀█
░▀░▀░▀▀▀░▀░▀░░░▀░░░▀▀▀░▀░▀░▀▀▀░░▀░░▀▀▀░▀▀▀░▀░▀░▀▀▀

*/


//utilidades (limpiar buffer, pausar, leer opcion)
//limpiamos para que no se vea feo por el /n que sobra
void limpiarBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

//funcion para leer una linea de texto con un prompt
string leerLinea(const string& prompt) {
    cout << prompt;
    string valor;
    getline(cin >> ws, valor);
    return valor;
}

//funcion para leer un double con un prompt, retorna true si se pudo leer correctamente
bool leerDouble(const string& prompt, double& valor) {
    cout << prompt;
    if (cin >> valor) {
        limpiarBuffer();
        return true;
    }
    cin.clear();
    limpiarBuffer();
    return false;
}

//funcion para leer un int con un prompt, retorna true si se pudo leer correctamente
bool leerInt(const string& prompt, int& valor) {
    cout << prompt;
    if (cin >> valor) {
        limpiarBuffer();
        return true;
    }
    cin.clear();
    limpiarBuffer();
    return false;
}

//funcion para leer un booleano con un prompt, retorna true si se pudo leer correctamente
bool leerBool(const string& prompt, bool& valor) {
    string texto = leerLinea(prompt);
    if (texto == "true") {
        valor = true;
        return true;
    }
    if (texto == "false") {
        valor = false;
        return true;
    }
    return false;
}

//esto es para que el usuario pueda leer el resultado antes de que se borre la pantalla
void pausar() {
    cout << "\nDoble enter para continuar...";
    limpiarBuffer();
    cin.get();
}

//aqui leo la opcion y me fijo si es una opcion validaS
int leerOpcion(int min, int max) {
    while (true) {
        cout << ">> ";
        string entrada;
        if (!getline(cin >> ws, entrada)) {
            cin.clear();
            cout << "Opcion invalida: ";
            continue;
        }
        try {
            size_t pos = 0;
            int op = stoi(entrada, &pos);
            if (pos == entrada.size() && op >= min && op <= max) {
                return op;
            }
        } catch (exception&) {
            // entrada no numerica
        }
        cout << "Opcion invalida: ";
    }
}

// adapted version of the ruta finding thing
bool imprimirRuta(Grafo* g, Nodo* origen, const string& destino, const string& ruta, bool& existeRuta) {
    if (!g || !origen || origen->visitado) {
        return existeRuta;
    }

    // if we got to destino, print the ruta and mark that we found a ruta
    if (origen->id == destino) {
        cout << endl << "Ruta ----------> " << ruta << destino;
        existeRuta = true;
        return existeRuta;
    }

    // if not we mark this nodo as visited and keep looking
    origen->visitado = true;

    Arista* tempA = origen->listaAristas;

    // check every edge
    while (tempA != nullptr) {
        if (tempA->activa) {
            imprimirRuta(g, buscarNodo(g, tempA->destino_id), destino, ruta + origen->id + "-", existeRuta);
        }
        tempA = tempA->siguiente;
    }

    origen->visitado = false;
    return existeRuta;
}

// also just stolen from the alajuela one
bool rutaCorta(Grafo* g, Nodo* origen, const string& destino, const string& ruta, int distanciaActual, string& rutaMenor, int& distanciaMenor, bool& existeRuta) {
    if (!g || !origen || origen->visitado) {
        return existeRuta;
    }

    // if we got to destino, check if this ruta is better than the best one we found and mark that we found a ruta
    if (origen->id == destino) {
        string rutaCompleta = ruta + destino;

        if (!existeRuta || distanciaActual < distanciaMenor) {
            rutaMenor = rutaCompleta;
            distanciaMenor = distanciaActual;
        }
        existeRuta = true;
        return existeRuta;
    }

    origen->visitado = true;

    Arista* tempA = origen->listaAristas;

    // check every edge
    while (tempA != nullptr) {
        if (tempA->activa) {
            rutaCorta(g, buscarNodo(g, tempA->destino_id), destino, ruta + origen->id + "-", distanciaActual + static_cast<int>(tempA->costo), rutaMenor, distanciaMenor, existeRuta);
        }
        tempA = tempA->siguiente;
    }

    origen->visitado = false;
    return existeRuta;
}

/*
░█░█░█▀▄░█░█░█▀▀░█░█░█▀█░█░░
░█▀▄░█▀▄░█░█░▀▀█░█▀▄░█▀█░█░░
░▀░▀░▀░▀░▀▀▀░▀▀▀░▀░▀░▀░▀░▀▀▀
*/ 

// basically coppied from the one that was uploaded just a bit adapted
struct UnionFind {
    unordered_map<string, string> padre;
    unordered_map<string, int>    rango;

    void hacerConjunto(string& id) {
        padre[id] = id;
        rango[id] = 0;
    }

    string encontrar(string& id) {
        if (padre[id] != id)
            padre[id] = encontrar(padre[id]); // path compression
        return padre[id];
    }

    void unir(string& a, string& b) {
        string raizA = encontrar(a);
        string raizB = encontrar(b);
        if (raizA == raizB) return;

        if (rango[raizA] < rango[raizB])      padre[raizA] = raizB;
        else if (rango[raizA] > rango[raizB]) padre[raizB] = raizA;
        else { padre[raizB] = raizA; rango[raizA]++; }
    }
};

// takes a graph and returns the total weight
double calcularPesoTotalGrafo(Grafo* g) {
    if (!g) {
        return 0.0;
    }

    double pesoTotal = 0.0;

    for (Nodo* nodo : g->nodos) {
        Arista* actual = nodo->listaAristas;
        while (actual != nullptr) {
            if (actual->activa) {
                pesoTotal += actual->costo;
            }
            actual = actual->siguiente;
        }
    }

    return pesoTotal;
}

// just takes the list of aristas to calc the total weight
double calcularPesoTotalAristas(const vector<Arista*>& aristas) {
    double pesoTotal = 0.0;

    for (Arista* arista : aristas) {
        if (arista && arista->activa) {
            pesoTotal += arista->costo;
        }
    }

    return pesoTotal;
}

/// @brief Custom version of kruskal
/// @param aristasAleatorias List of the aristas
/// @param modo changes what it does, can either print to console, save to txt or, return peso total or cantidad de galaxias
/// @return Can vary, if modo is 3 it returns the cantidad de rutas, otherwise it returns el costo total
double kruskalAleatorio(const vector<Arista*>& aristasAleatorias, int modo) {
    UnionFind uf;
    vector<Arista*> resultado;

    // create new union-find sets for each node in the graph
    for (Arista* arista : aristasAleatorias) {
        uf.hacerConjunto(arista->origen_id);
        uf.hacerConjunto(arista->destino_id);
    }

    // iterate thorugh list of random artistas
    for (Arista* arista : aristasAleatorias) {
        // Only consider active edges
        if (!arista->activa) continue;

        string raizOrigen  = uf.encontrar(arista->origen_id);
        string raizDestino = uf.encontrar(arista->destino_id);

        // Si están en conjuntos distintos implica que no forma ciclo
        if (raizOrigen != raizDestino) {
            resultado.push_back(arista);
            uf.unir(arista->origen_id, arista->destino_id);
        }
    }

    const double costoTotal = calcularPesoTotalAristas(resultado);
    const int cantidadRutas = static_cast<int>(resultado.size());

    switch (modo) {
        case 1:
            if (!guardarResultadoKruskalTxt(resultado, costoTotal)) {
                cout << "No se pudo escribir el archivo de Kruskal." << endl;
            }
            break;
        case 2:
            // not using this one anymore but too lazy 2 change
            break;
        case 3:
            return static_cast<double>(cantidadRutas);
        case 0:
        default:
            cout << "Aristas del árbol resultante (Kruskal aleatorio):\n";
            for (Arista* a : resultado) {
                cout << a->origen_id << " --> " << a->destino_id << "  costo: " << a->costo << "  tiempo: " << a->tiempo_dias << " días" << "  [" << a->tipo << "]\n";
            }
            cout << "Costo total: " << costoTotal << "\n";
            break;
    }

    return costoTotal;
}

/// @brief gets list of galaxias with aristas and orderes them
/// @param galaxiasConectividad
void ordenarConectividadInsercion(vector<pair<string, int>>& galaxiasConectividad) {
    const int cantidadNodos = static_cast<int>(galaxiasConectividad.size());

    for (int i = 1; i < cantidadNodos; ++i) {
        pair<string, int> actual = galaxiasConectividad[i];
        int j = i - 1;

        while (j >= 0 && galaxiasConectividad[j].second < actual.second) {
            galaxiasConectividad[j + 1] = galaxiasConectividad[j];
            --j;
        }

        galaxiasConectividad[j + 1] = actual;
    }
}
