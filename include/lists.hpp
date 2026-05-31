#ifndef LISTS_HPP
#define LISTS_HPP

#include <string>

using namespace std;

struct Viaje{
    string id;
    string nave_id;
    string ruta_id;
    
    string fecha;

    double costo_real;
    bool exitoso;

    string nave_nombre;
    string origen_nombre;
    string destino_nombre;

    Viaje* siguiente;

    Viaje(string id, string nave_id, string ruta_id, string fecha, double costo_real, bool exitoso, string nave_nombre, string origen_nombre, string destino_nombre) {
        this->id = id;
        this->nave_id = nave_id;
        this->ruta_id = ruta_id;
        this->fecha = fecha;
        this->costo_real = costo_real;
        this->exitoso = exitoso;
        this->nave_nombre = nave_nombre;
        this->origen_nombre = origen_nombre;
        this->destino_nombre = destino_nombre;
        this->siguiente = nullptr;
    }
};

struct Nave{
    string id;
    string codigo;
    string nombre;

    int capacidad;
    int velocidad_maxima;

    bool activa;

    Viaje* viajes;
    Nave* siguiente;

    Nave(string id, string codigo, string nombre, int capacidad, int velocidad_maxima, bool activa) {
        this->id = id;
        this->codigo = codigo;
        this->nombre = nombre;
        this->capacidad = capacidad;
        this->velocidad_maxima = velocidad_maxima;
        this->activa = activa;
        this->viajes = nullptr;
        this->siguiente = nullptr;
    }
};

#endif