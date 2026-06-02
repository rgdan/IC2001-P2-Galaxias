#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>
#include <utility>

#include "graph.hpp"

using namespace std;

void limpiarBuffer();

string leerLinea(const string& prompt);

bool leerDouble(const string& prompt, double& valor);
bool leerInt(const string& prompt, int& valor);
bool leerBool(const string& prompt, bool& valor);

void pausar();

int leerOpcion(int min, int max);

bool imprimirRuta(Grafo* g, Nodo* origen, const string& destino, const string& ruta, bool& existeRuta);
bool rutaCorta(Grafo* g, Nodo* origen, const string& destino, const string& ruta, int distanciaActual, string& rutaMenor, int& distanciaMenor, bool& existeRuta);

void kruskalAleatorio(Grafo* grafo, const vector<Arista*>& aristasAleatorias, bool guardarEnTxt = false);

void ordenarConectividadInsercion(vector<pair<string, int>>& galaxiasConectividad);

#endif
