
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
Nodo* buscarNodo(Grafo* g, string id);
bool existeAristaId(Grafo* g, string id);

bool agregarNodo(Grafo* g, string id, string codigo, string nombre, string tipo, double x, double y, double z, string descripcion);
bool agregarArista(Grafo* g, string id, string origen_id, string destino_id, string tipo, double costo, double tiempo_dias, bool activa);

bool eliminarNodo(Grafo* g, string id);
bool eliminarArista(Grafo* g, string id);

bool modificarNodo(Grafo* g, string id, string codigo, string nombre, string tipo, double x, double y, double z, string descripcion);
bool modificarArista(Grafo* g, string id, string origen_id, string destino_id, string tipo, double costo, double tiempo_dias, bool activa);

void imprimirNodos(Grafo* g);
void imprimirAristas(Grafo* g);

void resetVisitados(Grafo* g);

void limpiarGrafo(Grafo* g);

bool agregarAristaKruskal(Arista*& head, string id, string origen_id, string destino_id, string tipo, double costo, double tiempo_dias, bool activa);
void imprimirAristasKruskal(Arista* head);
void limpiarAristasKruskal(Arista*& head);

#endif
