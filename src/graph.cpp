#include "graph.hpp"

/// @brief Busca un nodo en el grafo por su ID
/// @param g El grafo donde buscar
/// @param id El ID del nodo a buscar
/// @return El nodo encontrado o nullptr si no existe
Nodo* buscarNodo(Grafo* g, const string& id) {
    for (auto n : g->nodos) {
        if (n->id == id) return n;
    }
    return nullptr;
}

/// @brief Agrega un nodo al grafo
/// @param g El grafo donde agregar
/// @param id El ID del nodo
/// @param codigo El codigo del nodo
/// @param nombre El nombre del nodo
/// @param tipo El tipo del nodo
/// @param x Coordenada X
/// @param y Coordenada Y
/// @param z Coordenada Z
/// @param descripcion Descripcion del nodo
void agregarNodo(Grafo* g, const string& id, const string& codigo, const string& nombre, const string& tipo, double x, double y, double z, const string& descripcion) {
    if (buscarNodo(g, id) != nullptr) return;

    Nodo* nuevo = new Nodo;
    nuevo->id = id;
    nuevo->codigo = codigo;
    nuevo->nombre = nombre;
    nuevo->tipo = tipo;
    nuevo->x = x;
    nuevo->y = y;
    nuevo->z = z;
    nuevo->descripcion = descripcion;
    nuevo->listaAristas = nullptr;
    nuevo->visitado = false;
    g->nodos.push_back(nuevo);
}

/// @brief Agrega una arista al grafo
/// @param g El grafo donde agregar
/// @param id El ID de la arista
/// @param origen_id ID del nodo origen
/// @param destino_id ID del nodo destino
/// @param tipo Tipo de arista
/// @param costo Costo de la arista
/// @param tiempo_dias Tiempo en dias
/// @param activa Indica si la arista esta activa
void agregarArista(Grafo* g, const string& id, const string& origen_id, const string& destino_id, const string& tipo, double costo, double tiempo_dias, bool activa) {
    Nodo* nOrigen = buscarNodo(g, origen_id);
    Nodo* nDestino = buscarNodo(g, destino_id);

    if (!nOrigen || !nDestino) return;

    Arista* nuevaArista = new Arista;
    nuevaArista->id = id;
    nuevaArista->origen_id = origen_id;
    nuevaArista->destino_id = destino_id;
    nuevaArista->tipo = tipo;
    nuevaArista->costo = costo;
    nuevaArista->tiempo_dias = tiempo_dias;
    nuevaArista->activa = activa;
    nuevaArista->siguiente = nOrigen->listaAristas;
    nOrigen->listaAristas = nuevaArista;
}

/// @brief Resetea el estado de visitado de todos los nodos del grafo
/// @param g El grafo donde resetear los estados
void resetVisitados(Grafo* g) {
    for (auto n : g->nodos) {
        n->visitado = false;
    }
}

/// @brief Libera nodos y aristas del grafo y lo deja vacio
/// @param g El grafo a limpiar
void limpiarGrafo(Grafo* g) {
    if (!g) {
        return;
    }

    for (auto nodo : g->nodos) {
        Arista* actual = nodo->listaAristas;
        while (actual) {
            Arista* siguiente = actual->siguiente;
            delete actual;
            actual = siguiente;
        }
        delete nodo;
    }

    g->nodos.clear();
}
