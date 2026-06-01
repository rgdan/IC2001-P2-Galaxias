
#ifndef SYSTEMIO_HPP
#define SYSTEMIO_HPP

#include <string>

#include "graph.hpp"
#include "lists.hpp"

bool cargarGrafoDesdeUrl(const string& url, Grafo* g);
bool cargarNavesDesdeUrl(const string& url, Nave*& head);
bool cargarHistorialDesdeUrl(const string& url, Nave* head);

bool pingApi(const string& url);

#endif
