
#ifndef SYSTEMIO_HPP
#define SYSTEMIO_HPP

#include <string>
#include <vector>

#include "graph.hpp"
#include "lists.hpp"

bool cargarGrafoDesdeUrl(const string& url, Grafo* g);
bool cargarNavesDesdeUrl(const string& url, Nave*& head);
bool cargarHistorialDesdeUrl(const string& url, Nave* head);

bool cargarKruskalDesdeUrl(const string& url, Arista*& head);
bool guardarResultadoKruskalTxt(const std::vector<Arista*>& resultado, double costoTotal, const std::string& nombreArchivo = "kruskal.txt");

bool pingApi(const string& url);

#endif
