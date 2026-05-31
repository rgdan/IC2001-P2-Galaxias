
#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <string>
#include <vector>

using namespace std;

// Estructura para aristas
struct Arista {
	string id;
	string origen_id;
	string destino_id;
	string tipo;
	double costo;
	double tiempo_dias;
	bool activa;
	Arista* siguiente;
};

// Estructura para nodos
struct Nodo {
	string id;
	string codigo;
	string nombre;
	string tipo;
	double x;
	double y;
	double z;
	string descripcion;
	Arista* listaAristas;
	bool visitado;
};

// Estructura para manejar el grafo
struct Grafo {
	vector<Nodo*> nodos;
};

// Declaracion de funciones para manejar el grafo
// Se documentan en graph.cpp para no llenar este header de comentarios
Nodo* buscarNodo(Grafo* g, const string& id);
bool existeAristaId(Grafo* g, const string& id);

void agregarNodo(Grafo* g, const string& id, const string& codigo, const string& nombre, const string& tipo, double x, double y, double z, const string& descripcion);
void agregarArista(Grafo* g, const string& id, const string& origen_id, const string& destino_id, const string& tipo, double costo, double tiempo_dias, bool activa);

bool eliminarNodo(Grafo* g, const string& id);
bool eliminarArista(Grafo* g, const string& id);

bool modificarNodo(Grafo* g, const string& id, const string& codigo, const string& nombre, const string& tipo, double x, double y, double z, const string& descripcion);
bool modificarArista(Grafo* g, const string& id, const string& origen_id, const string& destino_id, const string& tipo, double costo, double tiempo_dias, bool activa);

void imprimirNodos(Grafo* g);
void imprimirAristas(Grafo* g);

void resetVisitados(Grafo* g);

void limpiarGrafo(Grafo* g);

#endif
