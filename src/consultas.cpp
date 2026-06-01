#include <iostream>

#include "consultas.hpp"
#include "graph.hpp"
#include "lists.hpp"
#include "utils.hpp"

using namespace std;

/// @brief 1. Mostrar todas las rutas posibles desde una galaxia
/// @param g Grafo con las galaxias y rutas
void consulta_rutasPosiblesDesdeGalaxia(Grafo* g) {
    cout << "Consulta: Rutas posibles desde una galaxia" << endl;

    // check to see if we have galaxies
    if (!g || g->nodos.empty()) {
        cout << "No hay galaxias registradas." << endl;
        return;
    }

    cout << "Galaxias disponibles:" << endl;
    imprimirNodos(g);

    string origen = leerLinea("Digite el ID de la galaxia de origen: ");
    string destino = leerLinea("Digite el ID de la galaxia de destino: ");

    Nodo* nodoOrigen = buscarNodo(g, origen);
    Nodo* nodoDestino = buscarNodo(g, destino);

    // check if the galaxies work
    if (!nodoOrigen || !nodoDestino) {
        cout << "Error: Error al buscar una de las galaxias." << endl;
        return;
    }

    if (nodoOrigen == nodoDestino) {
        cout << "La galaxia de origen y destino es la misma." << endl;
        return;
    }

    resetVisitados(g);
    bool existeRuta = false;
    imprimirRuta(g, nodoOrigen, destino, "", existeRuta);
    resetVisitados(g);

    if (!existeRuta) {
        cout << "No se encontraron rutas posibles entre esas galaxias." << endl;
        return;
    }

    cout << endl;
}

/// @brief 2. Indicar la ruta de menor costo entre dos galaxias
/// @param g Grafo con las galaxias y ruta
void consulta_rutaMenorCostoEntreGalaxias(Grafo* g){

    cout << "Consulta: Ruta de menor costo entre dos galaxias" << endl;
    // check to see if we have galaxies
    if (!g || g->nodos.empty()) {
        cout << "No hay galaxias registradas." << endl;
        return;
    }

    cout << "Galaxias disponibles:" << endl;
    imprimirNodos(g);

    string origen = leerLinea("Digite el ID de la galaxia de origen: ");
    string destino = leerLinea("Digite el ID de la galaxia de destino: ");

    Nodo* nodoOrigen = buscarNodo(g, origen);
    Nodo* nodoDestino = buscarNodo(g, destino);

    // check if the galaxies work
    if (!nodoOrigen || !nodoDestino) {
        cout << "Error: Error al buscar una de las galaxias." << endl;
        return;
    }

    if (nodoOrigen == nodoDestino) {
        cout << "La galaxia de origen y destino es la misma." << endl;
        return;
    }

    string rutaMenor = "";
    int distanciaMenor = 0;
    bool existeRuta = false;

    resetVisitados(g);
    rutaCorta(g, nodoOrigen, destino, "", 0, rutaMenor, distanciaMenor, existeRuta);
    resetVisitados(g);

    if (!existeRuta) {
        cout << "No se encontraron rutas posibles entre esas galaxias." << endl;
        return;
    }

    cout << "La ruta mas corta es: " << rutaMenor << endl;
    cout << "Distancia total: " << distanciaMenor << endl;

}

//3. Mostrar el arbol de conexiones resultante del algoritmo de Kruskal
void consulta_arbolKruskal(Grafo* g);

/// @brief 4. Consultar el historial de viajes por nave
/// @param head 
void consulta_historialViajesPorNave(Nave* head) {
    cout << "Consulta: Historial de viajes por nave" << endl;
    if (!head) {
        cout << "No hay naves registradas." << endl;
        return;
    }

    cout << "Naves disponibles:" << endl;

    imprimirNaves(head);

    string id = leerLinea("Digite el ID de la nave para consultar su historial de viajes: ");
    Nave* nave = buscarNave(head, id);

    if (!nave) {
        cout << "Error: nave no encontrada." << endl;
        return;
    }

    cout << "Historial de viajes para la nave " << nave->nombre << ":" << endl;

    if (!nave->viajes) {
        cout << "No hay viajes registrados para esta nave." << endl;
        return;
    }

    imprimirViaje(head, id);
}
