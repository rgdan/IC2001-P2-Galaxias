#include <iostream>

#include "consultas.hpp"
#include "graph.hpp"
#include "lists.hpp"
#include "utils.hpp"

using namespace std;

//1. Mostrar todas las rutas posibles desde una galaxia
// Todas las rutas possibles? Tipo usar BFS?
void consulta_rutasPosiblesDesdeGalaxia(Grafo* g);

//2. Indicar la ruta de menor costo entre dos galaxias
// Dijkstra? o Bellman‑Ford pero creo q no pq no hay negativos

//3. Mostrar el arbol de conexiones resultante del algoritmo de Kruskal
// pues si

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
