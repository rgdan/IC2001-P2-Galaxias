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

// Viajes
Viaje* buscarViaje(Nave* head, string id);
bool validateDataViaje(Nave* head, string id, string nave_id, string ruta_id, string fecha, double costo_real, bool exitoso, string nave_nombre, string origen_nombre, string destino_nombre, bool validarDuplicado);
bool agregarViaje(Nave* head, string id, string nave_id, string ruta_id, string fecha, double costo_real, bool exitoso, string nave_nombre, string origen_nombre, string destino_nombre);
bool eliminarViaje(Nave* head, string id);
bool modificarViaje(Nave* head, string id, string nave_id, string ruta_id, string fecha, double costo_real, bool exitoso, string nave_nombre, string origen_nombre, string destino_nombre);
void imprimirViaje(Nave* head, string nave_id);
void imprimirViajes(Nave* head);
bool eliminarViajesDeNave(Nave* nave);

// Naves
Nave* buscarNave(Nave* head, string id);
bool validarNaveDatos(Nave* head, string id, string codigo, string nombre, int capacidad, int velocidad_maxima, bool activa, bool validarDuplicado);
bool agregarNave(Nave*& head, string id, string codigo, string nombre, int capacidad, int velocidad_maxima, bool activa);
bool eliminarNave(Nave*& head, string id);
bool modificarNave(Nave* head, string id, string codigo, string nombre, int capacidad, int velocidad_maxima, bool activa);
void imprimirNaves(Nave* head);
void eliminarTodasLasNaves(Nave*& head);

#endif