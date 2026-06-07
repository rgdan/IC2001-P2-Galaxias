#include "reportes.hpp"
#include "graph.hpp"
#include "utils.hpp"
#include "systemio.hpp"

#include <fstream>
#include <iostream>

/// @brief 1. Rutas mas cortas generadas, iterate over each nodo and save shortes route (im tired of doing seperate functions)
/// @param g Grafo
void reporte_rutasMasCortas(Grafo* g){
	if (!g || g->nodos.empty()) {
		cout << "No hay galaxias registradas para generar el reporte de rutas cortas." << endl;
		return;
	}

	// tired of doiing seperate functions, easier if i just put it here too
	ofstream archivo("rutas_cortas.txt");
	if (!archivo.is_open()) {
		cout << "No se pudo crear el archivo de rutas cortas." << endl;
		return;
	}

	archivo << "[ RUTAS CORTAS ] \n";
	archivo << "\n";

	for (Nodo* nodoOrigen : g->nodos) {
		archivo << "#######################" << " Rutas cortas desde " << nodoOrigen->nombre << " #######################" << "\n";

		for (Nodo* nodoDestino : g->nodos) {
			if (nodoOrigen == nodoDestino) {
				continue;
			}

			resetVisitados(g);

			string rutaMenor = "";
			int distanciaMenor = 0;
			bool existeRuta = false;

			rutaCorta(g, nodoOrigen, nodoDestino->id, "", 0, rutaMenor, distanciaMenor, existeRuta);

			if (existeRuta) {
				archivo << "##" << " Ruta corta hacia " << nodoDestino->nombre << " ##" << "\n";
				archivo << rutaMenor << "\n";
				archivo << "Distancia total: " << distanciaMenor << "\n";
			} else {
				archivo << "##" << " Ruta corta hacia " << nodoDestino->nombre << " ##" << "\n";
				archivo << "No se encontro ruta\n";
			}
			archivo << "\n";
		}

		archivo << "\n";
		archivo << "\n";
	}

	resetVisitados(g);
	cout << "Reporte de rutas cortas generado en rutas_cortas.txt." << endl;
}

//3. Cantidad de rutas calculadas
// solucion: cuantas rutas genera kruskal al final
void reporte_cantidadRutasCalculadas(const vector<Arista*>& aristasKruskal){
	if (aristasKruskal.empty()) {
		cout << "No hay aristas Kruskal cargadas para calcular la cantidad de rutas." << endl;
		return;
	}

	const int cantidadRutas = static_cast<int>(kruskalAleatorio(aristasKruskal, 3));

	ofstream archivo("cantidad_rutas_calculadas.txt");
	if (!archivo.is_open()) {
		cout << "No se pudo crear el archivo de cantidad de rutas calculadas." << endl;
		return;
	}

	archivo << "Cantidad de rutas calculadas\n";
	archivo << "Total de aristas en el resultado de Kruskal: " << cantidadRutas << "\n";

	cout << "Reporte de cantidad de rutas generado en cantidad_rutas_calculadas.txt." << endl;
}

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


/// @brief 5. Comparacion entre rutas originales y optimizadas | compara el peso total del grafo original con el peso total del grafo optimizado generado por kruskal, y guarda la comparacion en un txt
/// @param g Grafo original
/// @param aristasKruskal Aristas del grafo optimizado generado por krus
void reporte_comparacionRutasOriginalesOptimizada(Grafo* g, const vector<Arista*>& aristasKruskal){
	if (!g || g->nodos.empty()) {
		cout << "No hay grafo cargado para comparar rutas." << endl;
		return;
	}

	if (aristasKruskal.empty()) {
		cout << "No hay aristas Kruskal cargadas para comparar rutas." << endl;
		return;
	}

	const double pesoOriginal = calcularPesoTotalGrafo(g);
	const double pesoOptimizado = kruskalAleatorio(aristasKruskal, 2);

	ofstream archivo("comparacion_rutas.txt");
	if (!archivo.is_open()) {
		cout << "No se pudo crear el archivo de comparacion de rutas." << endl;
		return;
	}

	archivo << "Comparacion entre rutas originales y optimizadas\n";
	archivo << "Peso total grafo original: " << pesoOriginal << "\n";
	archivo << "Peso total grafo optimizado (Kruskal): " << pesoOptimizado << "\n";
	archivo << "Diferencia (original - optimizado): " << (pesoOriginal - pesoOptimizado) << "\n";

	cout << "Reporte de comparacion generado en comparacion_rutas.txt." << endl;
}

