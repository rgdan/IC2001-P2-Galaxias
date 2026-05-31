
#ifndef SYSTEMIO_HPP
#define SYSTEMIO_HPP

#include <string>

#include "graph.hpp"

bool cargarGrafoDesdeUrl(const string& url, Grafo* g);

bool pingApi(const string& url);

#endif
