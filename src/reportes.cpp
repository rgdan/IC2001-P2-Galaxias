#include "reportes.hpp"
#include "graph.hpp"
#include "utils.hpp"
#include "systemio.hpp"

#include <iostream>

//1. Rutas mas cortas generadas

// solucion: ruta mas corta entre todas las galaxias
// use the implementation that we used for the consulta and just iterative over each node

void reporte_rutasMasCortas();

//3. Cantidad de rutas calculadas
// solucion: cuantas rutas genera kruskal al final

void reporte_cantidadRutasCalculadas();

//4. Galaxias con mayor conectividad
// solucion: del grafo original contar la cantidad de aristas que tiene cada nodo y ordenarlas
// to store galaxy with the ammount of aristas it has use an array, get the total aristas, make array of that length, then in each cell include a 2 size array with the galaxy and the ammount of aristas it has, then sort them and save to a txt file
void reporte_galaxiasMayorConectividad(Grafo* g){
	if (!g) {
		cout << "Grafo no valido para reporte de galaxias con mayor conectividad." << endl;
		return;
	}

	const int cantidadNodos = static_cast<int>(g->nodos.size());

	// create array of galaxias with the ammount of aristas they have
	vector<pair<string, int>> galaxiasConectividad(cantidadNodos);

	// count the total ammount of aristas per nodo
	for (int i = 0; i < cantidadNodos; ++i) {
		Nodo* nodo = g->nodos[i];

		int cantidadAristas = 0;

		Arista* actual = nodo->listaAristas;

		while (actual != nullptr) {
			cantidadAristas++;
			actual = actual->siguiente;
		}

		galaxiasConectividad[i] = {nodo->nombre, cantidadAristas};
	}

	// order them and save to txt
	ordenarConectividadInsercion(galaxiasConectividad);
	guardarGalaxiasConectividadTxt(galaxiasConectividad);
	cout << "Reporte de galaxias con mayor conectividad generado exitosamente." << endl;
}

//5. Comparacion entre rutas originales y optimizadas
// solucion: imprimir peso total de grafo original vz grafo optimizado con kruskal

// requires both the normal graph and the kruskal aristas, sums up the total weight of the normal graph and the kruskal graph and saves output to file
void reporte_comparacionRutasOriginalesOptimizada();

