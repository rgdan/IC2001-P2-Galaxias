#include "utils.hpp"

#include <iostream>
#include <limits>
#include <vector>

#include "graph.hpp"
#include "lists.hpp"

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
        } catch (const exception&) {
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