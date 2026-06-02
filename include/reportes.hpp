#ifndef REPORTES_HPP
#define REPORTES_HPP

#include <vector>

#include "graph.hpp"

void reporte_rutasMasCortas(Grafo* g);
void reporte_cantidadRutasCalculadas(const vector<Arista*>& aristasKruskal);
void reporte_galaxiasMayorConectividad(Grafo* g);
void reporte_comparacionRutasOriginalesOptimizada(Grafo* g, const vector<Arista*>& aristasKruskal);

#endif