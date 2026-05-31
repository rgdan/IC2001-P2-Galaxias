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
/// @param datos Los datos del nodo a agregar
void agregarNodo(Grafo* g, const Nodo& datos) {
    if (buscarNodo(g, datos.id) != nullptr) return;

    Nodo* nuevo = new Nodo;
    *nuevo = datos;
    nuevo->listaAristas = nullptr;
    nuevo->visitado = false;
    g->nodos.push_back(nuevo);
}

/// @brief Agrega una arista al grafo
/// @param g El grafo donde agregar
/// @param datos Los datos de la arista a agregar
void agregarArista(Grafo* g, const Arista& datos) {
    Nodo* nOrigen = buscarNodo(g, datos.origen_id);
    Nodo* nDestino = buscarNodo(g, datos.destino_id);

    if (!nOrigen || !nDestino) return;

    Arista* nuevaArista = new Arista;
    *nuevaArista = datos;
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
