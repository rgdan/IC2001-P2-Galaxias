#include "utils.hpp"

#include <iostream>
#include <limits>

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
